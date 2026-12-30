void neoKey() {
  //Serial.println("neoKey");
  for (uint8_t i = 0; i < 4; i++) {
    debouncers[i].update();
  }

  if (debouncers[0].rose()) {
    Serial.println("Start Journey");
    right_init_flag = true;
    right_state = STATE_RIGHT_INIT;
    behaviour = MOVE_RIGHT;

    isPlaying = true;
    isWaitSeconds = false;
    serial_flag = true;
    serialType = BOW;

    FRONT_BRAKE = 15;  // 2nd rail
    REAR_BRAKE = 14;
  }
  if (debouncers[1].rose()) {
    Serial.println("Bawiseom");

    realeaseBrakes();
    pullActuator();

    isPlaying = true;
    isWaitSeconds = true;
    serial_flag = true;
    serialType = RockIsland;
  }

  if (debouncers[2].rose()) {
    Serial.println("Stop");

    // stop ladder
    behaviour = MOVE_STOP;
    for (int i = 0; i < 15; i++) {
      servo_destination[i] = servo_default[i];
      servo_destination1[i] = servo_default[i];
    }


    // stop GF2
    isPlaying = false;
    sendAdaptor(0);
  }
  if (debouncers[3].rose()) {
    Serial.println("S4 preseed.");
    Serial.println("Start Journey");
    right_init_flag = true;
    right_state = STATE_RIGHT_INIT;
    behaviour = MOVE_RIGHT;

    isPlaying = true;
    isWaitSeconds = false;
    serial_flag = true;
    serialType = BOW;
    FRONT_BRAKE = 14;  // 2nd rail
    REAR_BRAKE = 15;
  }
}
