void moveRobot() {
  // 37 packet
  // TO DO checksum at the end
  if (incomingPacket[0] == 255) {
    Mode = incomingPacket[1];
    r_id = incomingPacket[2];
    t = incomingPacket[3] * 255 + incomingPacket[4];
    a1 = incomingPacket[5];
    a2 = incomingPacket[6];
    // 2bytes
    st1 = incomingPacket[7] * 255 + incomingPacket[8];
    //  if (st1 > max_step_count ) st1=max_step_count;
    //   if (st1 < min_step_count ) st1=min_step_count;

    servo_destination[0] = incomingPacket[9] * 255 + incomingPacket[10];
    servo_destination[1] = incomingPacket[11] * 255 + incomingPacket[12];
    servo_destination[2] = incomingPacket[13] * 255 + incomingPacket[14];
    servo_destination[3] = incomingPacket[15] * 255 + incomingPacket[16];
    servo_destination[4] = incomingPacket[17] * 255 + incomingPacket[18];
    servo_destination[5] = incomingPacket[19] * 255 + incomingPacket[20];
    servo_destination[6] = incomingPacket[21] * 255 + incomingPacket[22];
    servo_destination[7] = incomingPacket[23] * 255 + incomingPacket[24];
    servo_destination[8] = incomingPacket[25] * 255 + incomingPacket[26];
    servo_destination[9] = incomingPacket[27] * 255 + incomingPacket[28];
    servo_destination[10] = incomingPacket[29] * 255 + incomingPacket[30];
    servo_destination[11] = incomingPacket[31] * 255 + incomingPacket[32];
    servo_destination[12] = incomingPacket[33] * 255 + incomingPacket[34];
    servo_destination[13] = incomingPacket[35] * 255 + incomingPacket[36];  // light1
    servo_destination[14] = incomingPacket[37] * 255 + incomingPacket[38]; // light2
    //Serial.print("servo_destination: ");
    for (int i = 0; i < 15; i++) {
      //  Serial.print(servo_destination[i]);
      //  Serial.print(", ");
    }
    // Serial.println();
    for (int i = 0; i < 12  ; i++) {
      // get servo interval, pulselen[i] is the current position
      int difference = pulselen[i] - servo_destination[i];

      // Serial.print("diff = " );
      // Serial.println(difference);
      float value = abs(difference);

      // Serial.print("value = " );
      // Serial.println(value);
      if (value != 0) {
        servo_interval[i] =  t /  value ;
      } else {
        servo_interval[i] = 0;
      }
      //Serial.print(servo_interval[i]);
      // Serial.print(", ");
      /////////////////////////////////////////////////////////////////////////// don't move servo if it's too big vaule. it prevents abrubt movement of servos
      if (value > servo_move_threshold) servo_destination[i] = pulselen[i];
      //////////////////////////////////////////////////////////////////////////
    }
    //  Serial.println();
  }

  if (incomingPacket1[0] == 255) {
    Mode = incomingPacket1[1];
    r_id_1 = incomingPacket1[2];
    t_1 = incomingPacket1[3] * 255 + incomingPacket1[4];
    a1_1 = incomingPacket1[5];
    a2_1 = incomingPacket1[6];
    // 2bytes
    st1_1 = incomingPacket1[7] * 255 + incomingPacket1[8];
    //  if (st1 > max_step_count ) st1=max_step_count;
    //   if (st1 < min_step_count ) st1=min_step_count;

    servo_destination1[0] = incomingPacket1[9] * 255 + incomingPacket1[10];
    servo_destination1[1] = incomingPacket1[11] * 255 + incomingPacket1[12];
    servo_destination1[2] = incomingPacket1[13] * 255 + incomingPacket1[14];
    servo_destination1[3] = incomingPacket1[15] * 255 + incomingPacket1[16];
    servo_destination1[4] = incomingPacket1[17] * 255 + incomingPacket1[18];
    servo_destination1[5] = incomingPacket1[19] * 255 + incomingPacket1[20];
    servo_destination1[6] = incomingPacket1[21] * 255 + incomingPacket1[22];
    servo_destination1[7] = incomingPacket1[23] * 255 + incomingPacket1[24];
    servo_destination1[8] = incomingPacket1[25] * 255 + incomingPacket1[26];
    servo_destination1[9] = incomingPacket1[27] * 255 + incomingPacket1[28];
    servo_destination1[10] = incomingPacket1[29] * 255 + incomingPacket1[30];
    servo_destination1[11] = incomingPacket1[31] * 255 + incomingPacket1[32];
    servo_destination1[12] = incomingPacket1[33] * 255 + incomingPacket1[34];
    servo_destination1[13] = incomingPacket1[35] * 255 + incomingPacket1[36];  // light1
    servo_destination1[14] = incomingPacket1[37] * 255 + incomingPacket1[38]; // light2
    //Serial.print("servo_destination1: ");
    for (int i = 0; i < 15; i++) {
      //  Serial.print(servo_destination1[i]);
      //  Serial.print(", ");
    }
    // Serial.println();
    for (int i = 0; i < 12  ; i++) {
      // get servo interval, pulselen1[i] is the current position
      int difference = pulselen1[i] - servo_destination1[i];

      // Serial.print("diff = " );
      // Serial.println(difference);
      float value = abs(difference);

      // Serial.print("value = " );
      // Serial.println(value);
      if (value != 0) {
        servo_interval1[i] =  t_1 /  value ;
      } else {
        servo_interval1[i] = 0;
      }
      //Serial.print(servo_interval[i]);
      // Serial.print(", ");
      /////////////////////////////////////////////////////////////////////////// don't move servo if it's too big vaule. it prevents abrubt movement of servos
      if (value > servo_move_threshold) servo_destination1[i] = pulselen1[i];
      //////////////////////////////////////////////////////////////////////////
    }
    //  Serial.println();
  }


  ////////////////////////////////////////////////////////////////////////////////////////////// Mode 1
  if (Mode == 1) {

  }
  ////////////////////////////////////////////////////////////////////////////////////////////// Mode 0
  if (Mode == 0) {

    bno_destination = map(st1, 0, 23000, -90, 240);
    bno_int = round(bno_z);
    if (bno_int > bno_destination + 5) {
      step_size = -1;
    } else if (bno_int < bno_destination - 5) {
      step_size = 1;
    } else {
      step_size = 0;
    }

    bno1_destination = map(st1_1, 0, 23000, -90, 240);
    bno1_int = round(bno1_z);
    if (bno1_int > bno1_destination + 5) {
      step_size1 = -1;
    } else if (bno1_int < bno1_destination - 5) {
      step_size1 = 1;
    } else {
      step_size1 = 0;
    }

    Serial.print("ST1 : "); Serial.print(st1); Serial.print("  bnoz: "); Serial.print(bno_z); Serial.print("  bno_destination:" ); Serial.println(bno_destination);
    //   Serial.print(ST1 : );Serial.print(st1); Serial.print(  bnoz: );Serial.print(bno_z); Serial.print(  bno_destination: );Serial.println(bno_destination);
    if (millis() > lasttime_stepper_move + stepper_interval) {
      if (step_size != 0)stepper.move(step_size);
      if (step_size1 != 0)stepper1.move(step_size1);

      lasttime_stepper_move = millis();
      step_counter = step_counter + step_size;
      step_counter1 = step_counter1 + step_size1;
      //  stepper.enable();
      // Serial.print("step_counter = ");
      //  Serial.println(step_counter);
    }

    ////////////////////////////////// /////////////////////////////// Servo

    for (int i = 0; i < 12; i++) {

      ////////////////////////////////// set Servo pwm

      if (millis() > lasttime_servo_move[i] + servo_interval[i]) {

        //scaled_servo_destination[i] = map (servo_destination[i], 0, 254, SERVOMIN, SERVOMAX);
        //Serial.println(scaled_servo_destination[0]);
        //Serial.println(scaled_s1);
        if (pulselen[i] < servo_destination[i]) pulselen[i]++;
        if (pulselen[i] > servo_destination[i]) pulselen[i]--;
        lasttime_servo_move[i] = millis();
        //  pwm.setPWM(i, 0, pulselen[i]);

      }
      if (pulselen[i] != servo_destination[i]) {
        pwm.setPWM(i, 0, pulselen[i]);  /////////////////////// this is good!
      }

    }

    for (int i = 0; i < 10; i++) {

      ////////////////////////////////// set Servo pwm

      if (millis() > lasttime_servo_move1[i] + servo_interval1[i]) {

        //scaled_servo_destination[i] = map (servo_destination[i], 0, 254, SERVOMIN, SERVOMAX);
        //Serial.println(scaled_servo_destination[0]);
        //Serial.println(scaled_s1);
        if (pulselen1[i] < servo_destination1[i]) pulselen1[i]++;
        if (pulselen1[i] > servo_destination1[i]) pulselen1[i]--;
        lasttime_servo_move1[i] = millis();
        //  pwm.setPWM(i, 0, pulselen[i]);

      }
      if (pulselen1[i] != servo_destination1[i]) {
        pwm1.setPWM(i, 0, pulselen1[i]);  /////////////////////// this is good!
      }

    }

    ///////////////////////////////////////////////////////////////// eye
    // int scaled_e1 = map (e1, 0, 254, 0, 600);
    pwm.setPWM(13, 0, servo_destination[13]); // this was the original code
    //  Serial.println(servo_destination[13]);
    /*for testing
      //pwm.setPWM(13,0,servo_destination[13] - 1);
    */
  }
}
