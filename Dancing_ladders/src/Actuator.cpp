// ════════════════════════════════════════════════════════════════════
//  Actuator.cpp — linear actuator (push/pull/stop) and brake release
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void pushActuator() {
  actuatorPwm = _speed_pwm;
  digitalWrite(ACTUATOR_CONTROL_PIN1, HIGH);
  digitalWrite(ACTUATOR_CONTROL_PIN2, LOW);
}

void pullActuator() {
  actuatorPwm = _speed_pwm;
  digitalWrite(ACTUATOR_CONTROL_PIN1, LOW);
  digitalWrite(ACTUATOR_CONTROL_PIN2, HIGH);
}

void stopActuator() {
  actuatorPwm = 0;
  digitalWrite(ACTUATOR_CONTROL_PIN1, LOW);
  digitalWrite(ACTUATOR_CONTROL_PIN2, LOW);
}

void releaseBrakes() {
  pwm.setPWM(LEFT_BRAKE, 0, LEFT_SERVOMIN);  // Release the brakes
  pwm.setPWM(RIGHT_BRAKE, 0, LEFT_SERVOMIN);
}
