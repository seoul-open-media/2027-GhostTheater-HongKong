// ════════════════════════════════════════════════════════════════════
//  Xbee.cpp — Xbee command receiver (SoftwareSerial)
//
//  Serial packet format (28 raw bytes, no API-frame overhead):
//    1. start byte  : 255
//    2. robot id    : compared against this build's NAEL_ROBOT_ID
//    3. command     : COMMAND_HOMEPOSITION / COMMAND_PLAY_SEQUENCE / COMMAND_STOP
//    4..28          : 25 unused bytes (discarded)
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void checkXbee() {
  if (xbeeSerial.available() < XBEE_PACKET_BYTES) {
    return;
  }

  byte start_byte = xbeeSerial.read();
  byte robot_id = xbeeSerial.read();
  byte command = xbeeSerial.read();

  for (int i = 0; i < XBEE_PACKET_BYTES - 3; i++) {
    xbeeSerial.read();
  }

  if (start_byte == XBEE_START_BYTE && robot_id == NAEL_ROBOT_ID) {
    xbee_command = command;
    gotXbeeCommand = true;
    Serial.print("xbee_command= ");
    Serial.println(xbee_command);
  }

  // Drop anything left over so the next poll starts at a packet boundary.
  while (xbeeSerial.available()) {
    xbeeSerial.read();
  }
}
