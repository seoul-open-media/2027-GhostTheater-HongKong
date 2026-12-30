// ════════════════════════════════════════════════════════════════════
//  Stepper.cpp — stepper motor (BasicStepperDriver, DIR/STEP pins)
//
//  stepper_position is the software step counter; it is moved one step
//  every STEPPER_INTERVAL ms towards stepper_target (from the packet).
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void moveStepper() {
  int step_size = 0;
  if (stepper_position > stepper_target) {
    step_size = -1;
  } else if (stepper_position < stepper_target) {
    step_size = 1;
  }

  if (millis() > lasttime_stepper_move + STEPPER_INTERVAL) {
    if (step_size != 0) {
      stepper.move(step_size);
    }
    lasttime_stepper_move = millis();
    stepper_position += step_size;
  }
}
