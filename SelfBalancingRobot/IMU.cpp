#include "IMU.h"

void initIMU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1A);
  Wire.write(0x05);
  Wire.endTransmission();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1C);
  Wire.write(0x10);
  Wire.endTransmission();
}

void readIMU(float &rateRoll, float &ratePitch, float &rateYaw, float &accAngleRoll, float &accAnglePitch) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(); 
  Wire.requestFrom(MPU_ADDR, 6);
  int16_t accXLSB = Wire.read() << 8 | Wire.read();
  int16_t accYLSB = Wire.read() << 8 | Wire.read();
  int16_t accZLSB = Wire.read() << 8 | Wire.read();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x43);
  Wire.endTransmission();
  Wire.requestFrom(MPU_ADDR, 6);
  int16_t gyroX = Wire.read() << 8 | Wire.read();
  int16_t gyroY = Wire.read() << 8 | Wire.read();
  int16_t gyroZ = Wire.read() << 8 | Wire.read();

  rateRoll = (float)gyroX / 65.5;
  ratePitch = (float)gyroY / 65.5;
  rateYaw = (float)gyroZ / 65.5;

  float accX = (float)accXLSB / 4096 - 0.05;
  float accY = (float)accYLSB / 4096 + 0.03;
  float accZ = (float)accZLSB / 4096 - 0.03;

  accAngleRoll = atan(accY / sqrt(accX * accX + accZ * accZ)) * 1 / (3.142 / 180);
  accAnglePitch = -atan(accX / sqrt(accY * accY + accZ * accZ)) * 1 / (3.142 / 180);
}

void calibrateIMU(float &calRoll, float &calPitch, float &calYaw) {
  float sumRoll = 0, sumPitch = 0, sumYaw = 0;
  for (int i = 0; i < CALIBRATION_SAMPLES; i++) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x43);
    Wire.endTransmission();
    Wire.requestFrom(MPU_ADDR, 6);
    sumRoll += (float)(int16_t(Wire.read() << 8 | Wire.read())) / 65.5;
    sumPitch += (float)(int16_t(Wire.read() << 8 | Wire.read())) / 65.5;
    sumYaw += (float)(int16_t(Wire.read() << 8 | Wire.read())) / 65.5;
    delay(2);
  }
  calRoll = sumRoll / CALIBRATION_SAMPLES;
  calPitch = sumPitch / CALIBRATION_SAMPLES;
  calYaw = sumYaw / CALIBRATION_SAMPLES;
}
