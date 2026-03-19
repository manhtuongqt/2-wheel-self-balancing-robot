#ifndef IMU_H
#define IMU_H

#include <Wire.h>
#include "Config.h"

/**
 * @brief Khởi tạo và đọc dữ liệu từ cảm biến MPU6050
 */
void initIMU();
void readIMU(float &rateRoll, float &ratePitch, float &rateYaw, float &accAngleRoll, float &accAnglePitch);
void calibrateIMU(float &calRoll, float &calPitch, float &calYaw);

#endif
