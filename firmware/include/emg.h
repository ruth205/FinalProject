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
