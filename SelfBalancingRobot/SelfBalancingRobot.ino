/**
 * @file SelfBalancingRobot.ino
 * @author UET Robotics Student
 * @brief Project: 2-Wheel Self Balancing Robot using PID & Kalman Filter
 * @version 2.0
 */

#include <Wire.h>
#include "Config.h"
#include "KalmanFilter.h"
#include "PIDController.h"
#include "IMU.h"
#include "Motors.h"

// Đối tượng điều khiển
KalmanFilter kalman;
PIDController pid(DEFAULT_KP, DEFAULT_KI, DEFAULT_KD, MAX_INTEGRAL);

// Biến trạng thái
float rateRoll, ratePitch, rateYaw;
float calRoll, calPitch, calYaw;
float accAngleRoll, accAnglePitch;
uint32_t loopTimer;
float dt;

void setup() {
  Serial.begin(57600);
  Wire.setClock(400000);
  Wire.begin();
  delay(250);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);

  initIMU();
  initMotors();

  Serial.println("Đang hiệu chuẩn cảm biến...");
  calibrateIMU(calRoll, calPitch, calYaw);
  Serial.println("Hiệu chuẩn xong!");
  
  digitalWrite(LED_BUILTIN, LOW);
  loopTimer = micros();
}

void loop() {
  // Tính toán thời gian vòng lặp (dt)
  dt = (float)(micros() - loopTimer) / MICROSECOND;
  if (dt < MIN_DT) dt = SAMPLE_TIME; 

  // Đọc dữ liệu thô từ IMU
  readIMU(rateRoll, ratePitch, rateYaw, accAngleRoll, accAnglePitch);

  // Khử trôi (Bias removal)
  rateRoll -= calRoll;
  ratePitch -= calPitch;
  rateYaw -= calYaw;

  // Lọc Kalman kết hợp Accel & Gyro
  kalman.update(ratePitch, accAnglePitch, dt);
  float currentAngle = kalman.getAngle();

  // Tính toán PID
  float throttle = pid.compute(0.0f, currentAngle, dt);

  // Điều khiển động cơ
  driveMotors(throttle, currentAngle);

  // Debug thông tin hệ thống
  static uint32_t lastDebug = 0;
  if (millis() - lastDebug > 100) {
    Serial.print("Ang: "); Serial.print(currentAngle);
    Serial.print(" | Thr: "); Serial.print(throttle);
    Serial.print(" | dt: "); Serial.println(dt, 4);
    lastDebug = millis();
  }

  // Khóa tần số vòng lặp ở mức 250Hz (4ms)
  while (micros() - loopTimer < 4000);
  loopTimer = micros();
}
