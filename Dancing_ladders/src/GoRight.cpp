// ════════════════════════════════════════════════════════════════════
//  GoRight.cpp — "go RIGHT" errect/collapse state machine
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void goRight() {
  const LadderCalibration& cal = ladderCalibration();

  switch (right_state) {
    /////////////////////////////////////////////////// GO RIGHT UP
    case STATE_RIGHT_INIT:
      if (right_init_flag == true) {
        // release brakes for initial errect
        pwm.setPWM(LEFT_BRAKE, 0, LEFT_SERVOMIN);
        pwm.setPWM(RIGHT_BRAKE, 0, cal.rightBrakePulse);
      } else {
        pwm.setPWM(LEFT_BRAKE, 0, LEFT_SERVOMIN);
        pwm.setPWM(RIGHT_BRAKE, 0, cal.rightBrakePulse);
      }
      pullActuator();
      right_state = STATE_RIGHT_CHECK_SENSOR;
      break;

    case STATE_RIGHT_CHECK_SENSOR:
      if (ladder_state == ERRECTED) {
        right_state = STATE_RIGHT_ERRECT_SUCCESS;
      } else if (ladder_state == INBETWEEN) {
        right_state = STATE_RIGHT_CHECK_SENSOR;
      } else {
        right_state = STATE_RIGHT_CHECK_SENSOR;
      }
      break;

    case STATE_RIGHT_ERRECT_SUCCESS:
      right_state = STATE_GO_RIGHT_COLLAPSE;
      break;

    ////////////////////////////////////////////////// GO RIGHT DOWN
    case STATE_GO_RIGHT_COLLAPSE:
      pwm.setPWM(LEFT_BRAKE, 0, cal.leftBrakePulse);
      pwm.setPWM(RIGHT_BRAKE, 0, RIGHT_SERVOMIN);
      pushActuator();
      right_state = STATE_RIGHT_CHECK_SENSOR_COLLAPSE;
      break;

    case STATE_RIGHT_CHECK_SENSOR_COLLAPSE:
      if (ladder_state == ERRECTED) {
        right_state = STATE_RIGHT_CHECK_SENSOR_COLLAPSE;
      } else if (ladder_state == INBETWEEN) {
        right_state = STATE_RIGHT_CHECK_SENSOR_COLLAPSE;
      } else {
        right_state = STATE_RIGHT_COLLAPSE_SUCCESS;
      }
      break;

    case STATE_RIGHT_COLLAPSE_SUCCESS:
      right_state = STATE_RIGHT_INIT;
      right_init_flag = false;
      break;

    default:
      break;
  }
}
