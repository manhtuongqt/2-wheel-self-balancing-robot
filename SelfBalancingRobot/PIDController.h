#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

#include <Arduino.h>

/**
 * @class PIDController
 * @brief Điều khiển PID với bộ lọc thông thấp cho thành phần vi phân
 */
class PIDController {
  public:
    PIDController(float kp, float ki, float kd, float max_i);
    float compute(float setpoint, float input, float dt);
    void reset();

  private:
    float kp, ki, kd;
    float max_i;
    float integral;
    float last_input;
};

#endif
