#pragma once
#include "config.h"

typedef struct {
    void (*begin)();
    float (*read_bus_voltage)();
    float (*read_current_mA)();
} PowerMonitor;

#ifdef __cplusplus
extern "C" {
#endif

PowerMonitor *power_get_monitor();

#ifdef __cplusplus
}
#endif
#pragma once

namespace firmware {
namespace power {

struct PowerSample { float voltage_v; float current_a; float power_w; };

void init();
PowerSample read_logic();
PowerSample read_servo();

} // namespace power
} // namespace firmware
