#pragma once
#include "config.h"

typedef struct {
    void (*begin)();
    void (*start_sampling)();
    void (*stop_sampling)();
} EMGReader;

#ifdef __cplusplus
extern "C" {
#endif

EMGReader *emg_get_reader();

#ifdef __cplusplus
}
#endif
#pragma once
#include <cstdint>

// Minimal EMG reader interface (stubbed for native build/testing)
namespace firmware {
namespace emg {

struct Features {
    static constexpr int LEN = 24;
    float data[LEN];
};

void init();
void sample_isr();
Features extract_features();

} // namespace emg
} // namespace firmware
