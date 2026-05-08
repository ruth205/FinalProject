#include "../include/power_monitor.h"

namespace firmware { namespace power {

void init() {
    // Initialise INA219 devices on I2C in real firmware
}

PowerSample read_logic() {
    return PowerSample{3.3f, 0.15f, 0.495f};
}

PowerSample read_servo() {
    return PowerSample{6.6f, 0.0f, 0.0f};
}

}} // namespace
