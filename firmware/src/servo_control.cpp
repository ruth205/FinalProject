#include "servo_control.h"
#include <stdio.h>
#include <array>

static void servo_begin() { printf("Servo: init (stub)\n"); firmware::servo::init(); }
static void servo_set_gesture(int gesture_id) { printf("Servo: set_gesture %d (stub)\n", gesture_id); firmware::servo::set_gesture(gesture_id); }

static ServoController controller = {servo_begin, servo_set_gesture};

ServoController *servo_get_controller() { return &controller; }

namespace firmware {
namespace servo {

void init() { printf("firmware::servo::init() (stub)\n"); }

void set_joint_angle(int joint, float degrees) {
    printf("Set joint %d -> %.1f degrees (stub)\n", joint, degrees);
}

void set_gesture(int gesture_id) {
    // Simple mapping for demo purposes
    switch (gesture_id) {
    case 0: // Rest
        for (int j = 0; j < 6; ++j) set_joint_angle(j, 0.0f + 90.0f);
        break;
    case 1: // Fist
        for (int j = 0; j < 5; ++j) set_joint_angle(j, 60.0f);
        set_joint_angle(5, 90.0f);
        break;
    case 2: // Open hand
        for (int j = 0; j < 5; ++j) set_joint_angle(j, 0.0f);
        set_joint_angle(5, 90.0f);
        break;
    default:
        printf("Unknown gesture %d\n", gesture_id);
        break;
    }
}

std::array<float, 6> get_home_angles() { return {90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f}; }

} // namespace servo
} // namespace firmware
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
