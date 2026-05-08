#include "../include/imu.h"

namespace firmware { namespace imu {

void init() {
    // Real firmware initialises I2C + MPU-6050 here
}

ImuSample read() {
    ImuSample s{};
    s.roll = s.pitch = s.yaw = 0.0f;
    s.ax = s.ay = s.az = 0.0f;
    s.gx = s.gy = s.gz = 0.0f;
    return s;
}

}} // namespace
