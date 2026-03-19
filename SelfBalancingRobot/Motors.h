#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>
#include "Config.h"

/**
 * @brief Điều khiển động cơ DC qua H-bridge L298N
 */
void initMotors();
void driveMotors(float throttle, float currentPitch);

#endif
