#pragma once
#include "config.h"

typedef struct {
    void (*begin)();
    int (*read_force)(int idx);
} FSRReader;

#ifdef __cplusplus
extern "C" {
#endif

FSRReader *fsr_get_reader();

#ifdef __cplusplus
}
#endif
#pragma once

namespace firmware {
namespace fsr {

void init();
int read_channel(int ch); // returns ADC counts

} // namespace fsr
} // namespace firmware
