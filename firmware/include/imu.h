#pragma once

namespace firmware {
namespace imu {

struct ImuSample {
    float roll, pitch, yaw;
    float ax, ay, az;
    float gx, gy, gz;
};

void init();
ImuSample read();

} // namespace imu
} // namespace firmware
