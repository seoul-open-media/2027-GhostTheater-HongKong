// ════════════════════════════════════════════════════════════════════
//  GoLeft.cpp — "go LEFT" errect/collapse state machine
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void goLeft() {
  const LadderCalibration& cal = ladderCalibration();

  switch (left_state) {
    /////////////////////////////////////////////////// GO LEFT UP
    case STATE_LEFT_INIT:
      if (left_init_flag == true) {
        // release brakes for initial errect
        pwm.setPWM(LEFT_BRAKE, 0, cal.leftBrakePulse);
        pwm.setPWM(RIGHT_BRAKE, 0, RIGHT_SERVOMIN);
      } else {
        pwm.setPWM(LEFT_BRAKE, 0, cal.leftBrakePulse);
        pwm.setPWM(RIGHT_BRAKE, 0, RIGHT_SERVOMIN);
      }
      pullActuator();
      left_state = STATE_LEFT_CHECK_SENSOR;
      break;

    case STATE_LEFT_CHECK_SENSOR:
      if (ladder_state == ERRECTED) {
        left_state = STATE_LEFT_ERRECT_SUCCESS;
      } else if (ladder_state == INBETWEEN) {
        left_state = STATE_LEFT_CHECK_SENSOR;
      } else {
        left_state = STATE_LEFT_CHECK_SENSOR;
      }
      break;

    case STATE_LEFT_ERRECT_SUCCESS:
      left_state = STATE_GO_LEFT_COLLAPSE;
      break;

    ////////////////////////////////////////////////// GO LEFT DOWN
    case STATE_GO_LEFT_COLLAPSE:
      pwm.setPWM(LEFT_BRAKE, 0, LEFT_SERVOMIN);
      pwm.setPWM(RIGHT_BRAKE, 0, cal.rightBrakePulse);
      pushActuator();
      left_state = STATE_LEFT_CHECK_SENSOR_COLLAPSE;
      break;

    case STATE_LEFT_CHECK_SENSOR_COLLAPSE:
      if (ladder_state == ERRECTED) {
        left_state = STATE_LEFT_CHECK_SENSOR_COLLAPSE;
      } else if (ladder_state == INBETWEEN) {
        left_state = STATE_LEFT_CHECK_SENSOR_COLLAPSE;
      } else {
        left_state = STATE_LEFT_COLLAPSE_SUCCESS;
      }
      break;

    case STATE_LEFT_COLLAPSE_SUCCESS:
      left_state = STATE_LEFT_INIT;
      left_init_flag = false;
      break;

    default:
      break;
  }
}
