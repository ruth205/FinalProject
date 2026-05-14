#pragma once
#include "config.h"

typedef struct {
    void (*begin)();
    void (*read)();
} IMUReader;

#ifdef __cplusplus
extern "C" {
#endif

IMUReader *imu_get_reader();

#ifdef __cplusplus
}
#endif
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
