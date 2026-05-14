#include "classifier.h"
#include <stdio.h>

static void classifier_begin() { printf("Classifier: init (stub)\n"); }
static int classifier_predict(const float *features, int n_features) {
    (void)features; (void)n_features;
    // Stub: always predict class 0
    return 0;
}

static Classifier clf = {classifier_begin, classifier_predict};

Classifier *classifier_get() { return &clf; }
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
