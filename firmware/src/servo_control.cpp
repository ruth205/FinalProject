#include "../include/servo_control.h"
#include <array>

namespace firmware { namespace servo {

void init() {}

void set_joint_angle(int joint, float degrees) {
    (void)joint; (void)degrees;
}

void set_gesture(int gesture_id) { (void)gesture_id; }

std::array<float, 6> get_home_angles() {
    return {90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 0.0f};
}

}} // namespace
