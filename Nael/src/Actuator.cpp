// ════════════════════════════════════════════════════════════════════
//  Actuator.cpp — 2 linear actuators driven through 4 relays
//
//  A1 (standing actuator) -> RELAY1/RELAY2
//  A2 (standing actuator) -> RELAY3/RELAY4
//
//    command         pin A   pin B
//    ACTUATOR_UP     LOW     HIGH
//    ACTUATOR_STOP   LOW     LOW
//    ACTUATOR_DOWN   HIGH    LOW
//    anything else   HIGH    HIGH  (brake)
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

static void driveActuator(uint8_t pinA, uint8_t pinB, byte command) {
  switch (command) {
    case ACTUATOR_UP:
      digitalWrite(pinA, LOW);
      digitalWrite(pinB, HIGH);
      break;
    case ACTUATOR_STOP:
      digitalWrite(pinA, LOW);
      digitalWrite(pinB, LOW);
      break;
    case ACTUATOR_DOWN:
      digitalWrite(pinA, HIGH);
      digitalWrite(pinB, LOW);
      break;
    default:
      digitalWrite(pinA, HIGH);
      digitalWrite(pinB, HIGH);
      break;
  }
}

void moveActuators() {
  driveActuator(RELAY1_PIN, RELAY2_PIN, a1);
  driveActuator(RELAY3_PIN, RELAY4_PIN, a2);
}

void stopActuators() {
  driveActuator(RELAY1_PIN, RELAY2_PIN, ACTUATOR_STOP);
  driveActuator(RELAY3_PIN, RELAY4_PIN, ACTUATOR_STOP);
}
