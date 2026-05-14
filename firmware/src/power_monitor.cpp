#include "power_monitor.h"
#include <stdio.h>

static void pm_begin() { printf("PowerMonitor: init (stub)\n"); }
static float pm_read_bus() { return 0.0f; }
static float pm_read_current() { return 0.0f; }

static PowerMonitor monitor = {pm_begin, pm_read_bus, pm_read_current};

PowerMonitor *power_get_monitor() { return &monitor; }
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

// Native simulated readings helper
#ifdef NATIVE_BUILD
PowerSample simulated_read_logic() { return PowerSample{3.3f, 0.12f, 0.4f}; }
PowerSample simulated_read_servo() { return PowerSample{6.6f, 0.5f, 3.3f}; }
#endif
