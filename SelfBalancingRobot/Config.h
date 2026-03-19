#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

/**
 * @file Config.h
 * @brief Định nghĩa tham số và cấu hình chân cắm (Pinout)
 */

// --- Cấu hình Pin Động cơ (L298N) ---
#define ENA 9
#define IN1 8
#define IN2 7
#define ENB 3
#define IN3 5
#define IN4 4

// --- Tham số Hệ thống ---
const float SAMPLE_TIME = 0.004f;      // 4ms (250Hz)
const float MICROSECOND = 1000000.0f;
const float MIN_DT = 0.001f;
const float MAX_ANGLE = 25.0f;         // Ngưỡng an toàn (độ)
const float MIN_PWM = 5.0f;

// --- Tham số PID (Cấu hình mặc định) ---
const float DEFAULT_KP = 130.0f;
const float DEFAULT_KI = 2.0f;
const float DEFAULT_KD = 3.0f;
const float MAX_INTEGRAL = 100.0f;

// --- Tham số Cảm biến & Lọc ---
#define MPU_ADDR 0x68
const int CALIBRATION_SAMPLES = 2000;

#endif
