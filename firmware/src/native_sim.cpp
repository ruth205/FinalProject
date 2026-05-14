#include "native_sim.h"
#include "logger.h"
#include "emg.h"
#include "imu.h"
#include "power_monitor.h"

#include <thread>
#include <chrono>
#include <atomic>
#include <sstream>

namespace native_sim {

static std::atomic<bool> running{false};
static std::thread sample_thread;
static std::thread monitor_thread;

static int g_verbosity = 1;

static void sample_loop() {
    using namespace std::chrono_literals;
    while (running.load()) {
        // Call EMG sample ISR at ~1 kHz
        firmware::emg::sample_isr();
        if (g_verbosity > 1) firmware::logger::log_csv("EMG: sample_isr called");
        std::this_thread::sleep_for(1ms);
    }
}

static void monitor_loop() {
    using namespace std::chrono_literals;
    while (running.load()) {
        // Read IMU and power periodically and log CSV lines
        auto imu = firmware::imu::read();
        auto logic = firmware::power::read_logic();
        auto servo = firmware::power::read_servo();

        std::ostringstream ss;
        ss << "IMU," << imu.roll << "," << imu.pitch << "," << imu.yaw
           << ",AX," << imu.ax << ",AY," << imu.ay << ",AZ," << imu.az
           << ",LOG_BUS_V," << logic.bus_voltage << ",LOG_I," << logic.current
           << ",SRV_BUS_V," << servo.bus_voltage;
        if (g_verbosity > 0) firmware::logger::log_csv(ss.str());

        std::this_thread::sleep_for(100ms);
    }
}

void run_for_seconds(int seconds, int verbosity) {
    if (running.load()) return;
    g_verbosity = verbosity;
    running.store(true);
    sample_thread = std::thread(sample_loop);
    monitor_thread = std::thread(monitor_loop);

    std::this_thread::sleep_for(std::chrono::seconds(seconds));

    running.store(false);
    if (sample_thread.joinable()) sample_thread.join();
    if (monitor_thread.joinable()) monitor_thread.join();
}

} // namespace native_sim
