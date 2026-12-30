void debug() {
  if (DEBUG) {
    if (printMetro.check() == 1) {
      // Serial.print("Acceleration in g's");
      // Serial.print("\t");
      // Serial.print("X: ");
      // Serial.print(imu.data.accelX, 4);
      // Serial.print("\t");
      Serial.print("Y: ");
  //    Serial.print(bmi270.data.accelY, 4);
      Serial.print("\t");
      Serial.print("Switches");
      Serial.print("\t");
      Serial.print("postion_sense: ");
      Serial.println(position_sense);
    }
  }
}
