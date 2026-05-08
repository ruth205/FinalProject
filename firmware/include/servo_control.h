#pragma once
#include <array>

namespace firmware {
namespace servo {

void init();
void set_joint_angle(int joint, float degrees);
void set_gesture(int gesture_id);
std::array<float, 6> get_home_angles();

} // namespace servo
} // namespace firmware
