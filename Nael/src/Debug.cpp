// ════════════════════════════════════════════════════════════════════
//  Debug.cpp — heartbeat print + (DEBUG only) USB serial test commands
//
//  With DEBUG 1 in Nael.h the robot can be driven from the serial monitor
//  without an Xbee:  '1' = home position, '2' = dance, '3' = stop.
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void debug() {
  if (heartbeatMetro.check() == 1) {
    Serial.print("Heartbeat");
    Serial.println(heartbeat_counter);
    heartbeat_counter++;
  }
}

void checkSerialCommand() {
#if DEBUG
  if (!Serial.available()) {
    return;
  }

  char serial_byte = Serial.read();
  Serial.print("serial_byte = ");
  Serial.println(serial_byte);

  if (serial_byte == '1') {
    xbee_command = COMMAND_HOMEPOSITION;
    gotXbeeCommand = true;
  } else if (serial_byte == '2') {
    xbee_command = COMMAND_PLAY_SEQUENCE;
    gotXbeeCommand = true;
  } else if (serial_byte == '3') {
    xbee_command = COMMAND_STOP;
    gotXbeeCommand = true;
  }

  while (Serial.available()) {
    Serial.read();
  }
#endif
}
