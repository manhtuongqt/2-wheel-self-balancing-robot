#include "KalmanFilter.h"

KalmanFilter::KalmanFilter() : angle(0.0f), uncertainty(4.0f), bias(0.0f) {}

/**
 * @brief Cập nhật trạng thái bộ lọc Kalman
 * @param input_rate Tốc độ góc từ Gyroscope (deg/s)
 * @param measurement Góc từ Accelerometer (deg)
 * @param dt Thời gian lấy mẫu (s)
 */
void KalmanFilter::update(float input_rate, float measurement, float dt) {
  // Dự đoán (Predict)
  angle += dt * input_rate;
  uncertainty += dt * dt * 4 * 4; // Q_angle = 4, Q_bias = 4 (tùy chỉnh tham số)

  // Hiệu chỉnh (Update)
  float gain = uncertainty * 1.0f / (1.0f * uncertainty + 3 * 3); // R_measure = 3
  angle += gain * (measurement - angle);
  uncertainty = (1.0f - gain) * uncertainty;
}
