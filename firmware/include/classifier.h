#pragma once
#include <array>

namespace firmware {
namespace classifier {

void init();
int infer(const float *features, int len);

} // namespace classifier
} // namespace firmware
