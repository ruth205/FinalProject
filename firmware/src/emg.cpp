#include "emg.h"
#include <stdio.h>

static void emg_begin() { printf("EMG: begin (stub)\n"); }
static void emg_start() { printf("EMG: start sampling (stub)\n"); }
static void emg_stop() { printf("EMG: stop sampling (stub)\n"); }

static EMGReader reader = {emg_begin, emg_start, emg_stop};

EMGReader *emg_get_reader() { return &reader; }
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

#ifdef NATIVE_BUILD
// Provide a simple dummy sample ISR that populates a rolling buffer in native
void native_emit_sample(float *out_buffer, int channels) {
    static float t = 0.0f;
    t += 0.001f;
    for (int c = 0; c < channels; ++c) {
        out_buffer[c] = 0.1f * sinf(t * (1 + c));
    }
}
#endif
