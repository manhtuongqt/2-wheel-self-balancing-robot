#ifndef KALMAN_FILTER_H
#define KALMAN_FILTER_H

#include <Arduino.h>

/**
 * @class KalmanFilter
 * @brief Bộ lọc Kalman 1D tối ưu hóa cho lọc góc nghiêng của robot
 */
class KalmanFilter {
  public:
    KalmanFilter();
    void update(float input_rate, float measurement, float dt);
    float getAngle() const { return angle; }
    float getUncertainty() const { return uncertainty; }

  private:
    float angle;
    float uncertainty;
    float bias;
};

#endif
