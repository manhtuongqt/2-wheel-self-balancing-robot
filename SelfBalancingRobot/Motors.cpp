#include "Motors.h"

void initMotors() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void driveMotors(float throttle, float currentPitch) {
  float pwm = abs(throttle);
  if (pwm < MIN_PWM) pwm = 0.0f;

  analogWrite(ENA, pwm);
  analogWrite(ENB, pwm);

  // Ngắt an toàn nếu góc nghiêng quá lớn
  if (currentPitch < 30 && currentPitch > -30) {
    if (throttle < 0.0f) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    }
  } else {
    // Stop all
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}
