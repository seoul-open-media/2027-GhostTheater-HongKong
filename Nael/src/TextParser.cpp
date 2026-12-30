// ════════════════════════════════════════════════════════════════════
//  TextParser.cpp — read the motion sequence from the microSD card
//
//  Each line of r<ID>_start.txt / r<ID>_data.txt is one packet of
//  PACKET_BYTES (39) space-separated numbers, played back one line per
//  FRAME_INTERVAL. textParser() stores the current line in incomingPacket[];
//  MoveRobot.cpp decodes it. When the file ends the last packet stays active
//  so the servos finish moving to their final positions.
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

#include <string.h>

// Open `filename` from the start, closing any previously open sequence.
bool openSequence(const char* filename) {
  closeSequence();

  sequenceFile = SD.open(filename);
  currPacket = 0;
  sequenceFinished = false;

  if (!sequenceFile) {
    Serial.print("error opening ");
    Serial.println(filename);
    return false;
  }

  Serial.print("success opening ");
  Serial.println(filename);
  return true;
}

void closeSequence() {
  if (sequenceFile) {
    sequenceFile.close();
  }
}

// Read the next line into incomingPacket[]. Called once per frame.
void textParser() {
  if (sequenceFinished) {
    return;
  }

  if (!sequenceFile.available()) {
    closeSequence();
    sequenceFinished = true;
    Serial.print("--- Completed: ");
    Serial.print(currPacket);
    Serial.println(" packets ---");
    return;
  }

  char line[PACKET_LINE_MAX];
  size_t length = sequenceFile.readBytesUntil('\n', line, sizeof(line) - 1);
  line[length] = '\0';

  char* token = strtok(line, " \r");
  for (int i = 0; i < PACKET_BYTES; i++) {
    incomingPacket[i] = token ? (uint8_t)atoi(token) : 0;
    token = strtok(NULL, " \r");
  }

  currPacket++;
}
