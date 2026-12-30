// ════════════════════════════════════════════════════════════════════
//  PlayButton.cpp — physical play button (PLAY_BUTTON, active LOW)
//
//  Pressing the button starts the dance sequence, same as
//  COMMAND_PLAY_SEQUENCE from the Xbee.
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void checkPlayButton() {
  playButton.update();

  if (playButton.fell()) {
    startBehaviour(BEHAVIOUR_DANCE);
  }
}
