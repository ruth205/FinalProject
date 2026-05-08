#include "../include/classifier.h"
#include "../include/snn_weights.h"

namespace firmware { namespace classifier {

void init() {
    // Load weights (placeholder)
    (void)SNN_WEIGHTS_LEN;
}

int infer(const float *features, int len) {
    (void)features; (void)len;
    // Return rest gesture by default
    return 0;
}

}} // namespace
