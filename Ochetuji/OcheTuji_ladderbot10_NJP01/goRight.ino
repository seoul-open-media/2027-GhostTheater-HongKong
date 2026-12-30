void goRight() {
  switch (right_state) {
    /////////////////////////////////////////////////// GO RIGHT UP
    case STATE_RIGHT_INIT:
      if (right_init_flag == true) {
        // realease brakes for initial errect
        pwm1.setPWM(FRONT_BRAKE, 0, SERVOMIN); // Release the brakes
        pwm1.setPWM(REAR_BRAKE, 0, PULSE_LENGTH_FOR_BRAKE);
      }
      else {
        pwm1.setPWM(FRONT_BRAKE, 0, SERVOMIN); // PULSE_LENGTH_FOR_BRAKE
        pwm1.setPWM(REAR_BRAKE, 0, PULSE_LENGTH_FOR_BRAKE);
      }
      pullActuator();
      right_state = STATE_RIGHT_CHECK_SENSOR;
      //Serial.println("STATE_RIGHT_INIT");


      //
      break;


    case STATE_RIGHT_CHECK_SENSOR:
      if ( ladder_state == ERRECTED ) {
        right_state = STATE_RIGHT_ERRECT_SUCCESS;
        //Serial.println("ERRECTED");
      } else if (ladder_state == INBETWEEN) {
        ladder_state = INBETWEEN;
        //Serial.println("INBETWEEN");
        right_state = STATE_RIGHT_CHECK_SENSOR;
      } else {
        //Serial.println("Error1");
        right_state = STATE_RIGHT_CHECK_SENSOR;
      }
      break;

    case STATE_RIGHT_ERRECT_SUCCESS:
      //Serial.println("STATE_RIGHT_ERRECT_SUCCESS");
      right_state = STATE_GO_RIGHT_COLLAPSE;
      break;
    ////////////////////////////////////////////////// GO RIGHT DOWN
    case STATE_GO_RIGHT_COLLAPSE:
      pwm1.setPWM(FRONT_BRAKE, 0, PULSE_LENGTH_FOR_BRAKE);
      pwm1.setPWM(REAR_BRAKE, 0, SERVOMIN);
      pushActuator();
      right_state = STATE_RIGHT_CHECK_SENSOR_COLLAPSE;
      //Serial.println("STATE_GO_RIGHT_COLLAPSE");
      break;



    case STATE_RIGHT_CHECK_SENSOR_COLLAPSE:
      if (  ladder_state == ERRECTED ) {
        right_state = STATE_RIGHT_CHECK_SENSOR_COLLAPSE;
        //Serial.println("Error2");
      } else if (ladder_state == INBETWEEN) {

        //Serial.println("INBETWEEN");
        right_state = STATE_RIGHT_CHECK_SENSOR_COLLAPSE;
      } else {
        right_state = STATE_RIGHT_COLLAPSE_SUCCESS;
        //Serial.println("COLLAPSED");
      }
      break;

    case STATE_RIGHT_COLLAPSE_SUCCESS:
      //Serial.println("STATE_RIGHT_COLLAPSE_SUCCESS");
      right_state = STATE_RIGHT_INIT;
      right_init_flag = false;
      break;

    default:
      break;
  }
}
