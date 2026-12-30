// ════════════════════════════════════════════════════════════════════
//  NeoKey.cpp — 4-button keypad (manual control) debouncing + handling
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

bool key_A_predicate() {
  return neokey.read() & 0x01;
}
bool key_B_predicate() {
  return neokey.read() & 0x02;
}
bool key_C_predicate() {
  return neokey.read() & 0x04;
}
bool key_D_predicate() {
  return neokey.read() & 0x08;
}

PredicateDebouncer debouncers[4] = { PredicateDebouncer(&key_A_predicate, 5),
                                     PredicateDebouncer(&key_B_predicate, 5),
                                     PredicateDebouncer(&key_C_predicate, 5),
                                     PredicateDebouncer(&key_D_predicate, 5) };

void neoKey() {
  for (uint8_t i = 0; i < 4; i++) {
    debouncers[i].update();
  }

  if (debouncers[0].rose()) {
    Serial.println("Left pressed.");
    left_init_flag = true;
    left_state = STATE_LEFT_INIT;
    behaviour = MOVE;
    direction = LEFT;
    robotRunning = true;
    startTime = millis();
  }
  if (debouncers[1].rose()) {
    Serial.println("Right pressed.");
    right_init_flag = true;
    right_state = STATE_RIGHT_INIT;
    behaviour = MOVE;
    direction = RIGHT;
    robotRunning = true;
    startTime = millis();
  }
  if (debouncers[2].rose()) {
    Serial.println("Stop pressed.");
    behaviour = MOVE_STOP;
    robotRunning = false;
  }
  if (debouncers[3].rose()) {
    Serial.println("Home pressed.");
    left_init_flag = true;
    left_state = STATE_LEFT_INIT;
    postion_sense_check_flag = false;
    homeHoldActive = false;
    behaviour = MOVE_HOME;
  }
}
