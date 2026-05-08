#pragma once

namespace firmware {
namespace power {

struct PowerSample { float voltage_v; float current_a; float power_w; };

void init();
PowerSample read_logic();
PowerSample read_servo();

} // namespace power
} // namespace firmware
