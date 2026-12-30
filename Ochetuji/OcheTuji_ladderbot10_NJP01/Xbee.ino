void checkXbee() {

  // 255 robot_identifier b3 ~ b28
  if (xbeeSerial.available() > 27) {
    byte first_byte, second_byte, third_byte;
    first_byte = xbeeSerial.read();
    second_byte = xbeeSerial.read();
    third_byte = xbeeSerial.read();
    for (int i = 0; i < 25; i++) {
      byte discard = xbeeSerial.read();
    }
    if (first_byte == 255 && second_byte == 8) {

      xbee_command = third_byte;
      Serial.print("rxbeeCommand= ");
      Serial.println(xbee_command);
      gotXbeeCommand = true;

    } 
    while (xbeeSerial.available()) xbeeSerial.read();
  }

  // put your main code here, to run repeatedly:
  //   if (Serial2.available() > 16) { // 22
  //     byte first_byte = Serial2.read();
  //     char discard, readValue;
  //     if (first_byte == 0x7E) {
  //       for (int i = 0; i < 14; i++) { //20
  //         discard = Serial2.read();
  //         Serial.print(discard, HEX); Serial.print(", ");
  //       }
  //       readValue = Serial2.read();
  //       xbee_command = readValue - 48;
  //       discard = Serial2.read();
  //       Serial.print("readValue= "); Serial.print(readValue); Serial.print(", "); Serial.print("rxbeeCommand= "); Serial.println(xbee_command);
  //       gotXbeeCommand = true;



  //     } else {
  //       Serial.println("error correct process starts");
  // //      digitalWrite(13, HIGH);
  // //      delay(100);
  // //      digitalWrite(13, LOW);
  //       Serial2.clear();
  //       while(Serial2.available())Serial2.read();
  //       xbee_error++;
  //     }
  //   }
}

int sumOfAddress(int id) {
  int sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += address_Xbee[id][i];
  }
  return sum;
}

void sendCommand(int id, char value) {
  Serial2.write(0x7E);
  Serial2.write(0x0);   // Legnth MSB
  Serial2.write(0x0F);  // Legnth LSB
  Serial2.write(0x10);  // Frame Type
  Serial2.write(0x01);  // Frame ID
  // Mac Address
  //    Serial1.write(0x00);
  //    Serial1.write(0x13);
  //    Serial1.write(0xA2);
  //    Serial1.write(0x00);
  //    Serial1.write(0x41);
  //    Serial1.write(0xC2);
  //    Serial1.write(0xA7);
  //    Serial1.write(0x0F);
  for (int i = 0; i < 8; i++) {
    Serial2.write(address_Xbee[id][i]);
  }
  Serial2.write(0xFF);
  Serial2.write(0xFE);
  Serial2.write(0x0);  // Broadcast radius
  Serial2.write(0x0);  // Options
  Serial2.write(value);

  // long sum = 0x10 + 0x01 + 0x13 + 0xA2 + 0x41 + 0xc2 + 0xA7 + 0x0F + 0xFF + 0xFE + value;
  long sum = 0x10 + 0x01 + sumOfAddress(id) + 0xFF + 0xFE + value;
  //Serial.print((0xFF - (sum & 0xFF)), HEX);
  Serial2.write(0xFF - (sum & 0xFF));
}
