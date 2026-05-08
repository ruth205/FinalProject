#pragma once

namespace firmware {
namespace fsr {

void init();
int read_channel(int ch); // returns ADC counts

} // namespace fsr
} // namespace firmware
