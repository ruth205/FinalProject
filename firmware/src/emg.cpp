#include "../include/emg.h"
#include <cstring>

namespace firmware { namespace emg {

void init() {
    // Stub: initialise buffers or state if needed
}

void sample_isr() {
    // Called by timer ISR on ESP32 in real firmware. Stubbed here.
}

Features extract_features() {
    Features f;
    std::memset(f.data, 0, sizeof(f.data));
    return f;
}

}} // namespace
