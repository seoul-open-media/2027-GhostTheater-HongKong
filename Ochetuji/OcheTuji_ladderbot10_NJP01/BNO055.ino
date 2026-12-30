void calibrate() {

  /* Get the four calibration values (0..3) */
  /* Any sensor data reporting 0 should be ignored, */
  /* 3 means 'fully calibrated" */

  bnoSystem = bnoGyro = bnoAccel = bnoMag = 0;
  bnoSystem1 = bnoGyro1 = bnoAccel1 = bnoMag1 = 0;
  
  while (!bno.isFullyCalibrated() && !bno1.isFullyCalibrated())
  {
    bno.getCalibration(&bnoSystem, &bnoGyro, &bnoAccel, &bnoMag);
    bno1.getCalibration(&bnoSystem1, &bnoGyro1, &bnoAccel1, &bnoMag1);
    // displayCalibrationStatus();

    if (DEBUG)
    {
      /* Display the individual values */
      Serial.print("Sys:");
      Serial.print(bnoSystem, DEC);
      Serial.print(" G:");
      Serial.print(bnoGyro, DEC);
      Serial.print(" A:");
      Serial.print(bnoAccel, DEC);
      Serial.print(" M:");
      Serial.print(bnoMag, DEC);
      Serial.print(" Sys1:");
      Serial.print(bnoSystem1, DEC);
      Serial.print(" G1:");
      Serial.print(bnoGyro1, DEC);
      Serial.print(" A1:");
      Serial.print(bnoAccel1, DEC);
      Serial.print(" M1:");
      Serial.println(bnoMag1, DEC);
    }
  }

  adafruit_bno055_offsets_t offsets;
  bno.getSensorOffsets(offsets);
  EEPROM.put(qCalAddr, offsets);

  adafruit_bno055_offsets_t offsets1;
  bno1.getSensorOffsets(offsets1);
  EEPROM.put(qCalAddr1, offsets1);


  if (DEBUG)
    Serial.println("done calibrating");
}

// void serialEvent() {
//   serialState = 1;
//   char serial_byte = Serial.read();

//   if (DEBUG)
//   {
//     Serial.print("serial_byte = "); Serial.println(serial_byte);
//   }
  
//   if (serial_byte == 'A') {
//     serToAct = 1;
//   }

// }
