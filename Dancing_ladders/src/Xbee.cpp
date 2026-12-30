// ════════════════════════════════════════════════════════════════════
//  Xbee.cpp — Xbee command receiver (Serial2)
//
//  Serial packet format (3 raw bytes, no API-frame overhead):
//    1. start byte      : 255
//    2. ladder robot id : 1~5  (compared against this build's LADDER_ID)
//    3. command         : 0~9
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void checkXbee() {
  if (Serial2.available() >= 3) {

    byte start_byte = Serial2.read();
    Serial.print("start_byte= ");
    Serial.println(start_byte);
    if (start_byte == 255) {
      byte ladder_id = Serial2.read();
      byte command = Serial2.read();

      Serial.print("ladder_id= ");
      Serial.print(ladder_id);
      Serial.print(", command= ");
      Serial.println(command);

      if (ladder_id == LADDER_ID) {
        xbee_command = command;
        gotXbeeCommand = true;
      }
    } else {
      while (Serial2.available()) Serial2.read();
      Serial.println("error correct process starts");
      digitalWrite(13, HIGH);
      delay(100);
      digitalWrite(13, LOW);
      xbee_error++;
    }
  }
}
