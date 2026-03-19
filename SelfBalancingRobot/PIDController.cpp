#include "PIDController.h"

PIDController::PIDController(float kp, float ki, float kd, float max_i) 
  : kp(kp), ki(ki), kd(kd), max_i(max_i), integral(0.0f), last_input(0.0f) {}

/**
 * @brief Tính toán đầu ra PID
 * @param setpoint Góc cân bằng mục tiêu
 * @param input Góc thực tế hiện tại
 * @param dt Thời gian lấy mẫu
 * @return float Giá trị điều khiển (Throttle)
 */
float PIDController::compute(float setpoint, float input, float dt) {
  float error = setpoint - input;

  // Thành phần Tỉ lệ (Proportional)
  float p_term = kp * error;

  // Thành phần Tích phân (Integral) - kèm Anti-Windup
  integral += ki * error * dt;
  integral = constrain(integral, -max_i, max_i);

  // Thành phần Vi phân (Derivative) - tính trên thay đổi Input để tránh Derivative Kick
  float d_input = input - last_input;
  float d_term = -kd * d_input / dt;
  
  // Lưu trạng thái cho lần sau
  last_input = input;

  float output = p_term + integral + d_term;
  return constrain(output, -255.0f, 255.0f);
}

void PIDController::reset() {
  integral = 0.0f;
  last_input = 0.0f;
}
