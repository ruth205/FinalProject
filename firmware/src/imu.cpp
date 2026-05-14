#include "imu.h"
#include <stdio.h>

static void imu_begin() { printf("IMU: begin (stub)\n"); }
static void imu_read() { printf("IMU: read (stub)\n"); }

static IMUReader reader = {imu_begin, imu_read};

IMUReader *imu_get_reader() { return &reader; }
#include "../include/imu.h"

namespace firmware { namespace imu {

void init() {
    // Real firmware initialises I2C + MPU-6050 here
}

ImuSample read() {
    ImuSample s{};
    s.roll = s.pitch = s.yaw = 0.0f;
    s.ax = s.ay = s.az = 0.0f;
    s.gx = s.gy = s.gz = 0.0f;
    return s;
}

}} // namespace

// Provide a simple simulated variant when building natively: small oscillation
#ifdef NATIVE_BUILD
ImuSample simulated_read() {
    ImuSample s{};
    static float t = 0.0f;
    t += 0.01f;
    s.roll = 0.1f * sinf(t);
    s.pitch = 0.05f * sinf(t * 1.5f);
    s.yaw = 0.0f;
    s.ax = 0.01f * sinf(t * 2.0f);
    s.ay = 0.01f * sinf(t * 2.1f);
    s.az = 9.81f + 0.01f * sinf(t * 1.9f);
    s.gx = 0.0f; s.gy = 0.0f; s.gz = 0.0f;
    return s;
}
#endif
