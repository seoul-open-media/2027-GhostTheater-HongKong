// ════════════════════════════════════════════════════════════════════
//  Behaviour.cpp — start/stop the two SD sequences and dispatch commands
//
//  behaviour:
//    BEHAVIOUR_IDLE  — nothing playing, actuators stopped
//    BEHAVIOUR_HOME  — playing r<ID>_start.txt
//    BEHAVIOUR_DANCE — playing r<ID>_data.txt
//
//  Commands come from the Xbee (Xbee.cpp), the play button
//  (PlayButton.cpp) or the USB serial monitor (Debug.cpp, DEBUG only).
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

// Restart playback from the beginning of the sequence for `newBehaviour`.
// Returns false (and stays IDLE) if the SD file could not be opened.
bool startBehaviour(byte newBehaviour) {
  const char* filename = (newBehaviour == BEHAVIOUR_HOME) ? HOME_FILE : DANCE_FILE;

  if (!openSequence(filename)) {
    stopBehaviour();
    return false;
  }

  behaviour = newBehaviour;
  if (newBehaviour == BEHAVIOUR_HOME) {
    Serial.println("COMMAND_HOMEPOSITION");
  } else {
    Serial.println("COMMAND_PLAY_SEQUENCE");
  }
  return true;
}

// Stop playback. The actuator relays are switched off so the robot does not
// keep driving with the last packet (servos/stepper simply stop updating).
void stopBehaviour() {
  closeSequence();
  behaviour = BEHAVIOUR_IDLE;
  stopActuators();
  Serial.println("STOP");
}

// Act on the command stored in xbee_command by checkXbee()/checkSerialCommand().
void handleCommand() {
  gotXbeeCommand = false;

  switch (xbee_command) {
    case COMMAND_HOMEPOSITION:
      startBehaviour(BEHAVIOUR_HOME);
      break;
    case COMMAND_PLAY_SEQUENCE:
      startBehaviour(BEHAVIOUR_DANCE);
      break;
    case COMMAND_STOP:
      stopBehaviour();
      break;
    default:
      break;
  }
}
