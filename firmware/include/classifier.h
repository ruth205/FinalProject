#pragma once
#include "config.h"

typedef struct {
    void (*begin)();
    int (*predict)(const float *features, int n_features);
} Classifier;

#ifdef __cplusplus
extern "C" {
#endif

Classifier *classifier_get();

#ifdef __cplusplus
}
#endif
#pragma once
#include <array>

namespace firmware {
namespace classifier {

void init();
int infer(const float *features, int len);

} // namespace classifier
} // namespace firmware
