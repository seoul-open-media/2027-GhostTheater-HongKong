// ════════════════════════════════════════════════════════════════════
//  Servo.cpp — 12 servos + 1 light channel on the PCA9685
//
//  Servos (channels 0..11) are moved one pulse-length tick at a time
//  towards servo_destination[]; servo_interval[] (ms per tick) is derived
//  from the packet's frame time and the remaining distance so every servo
//  arrives roughly when the next packet is due. A destination that jumps
//  by more than SERVO_MOVE_THRESHOLD is ignored (servo stays put).
//  The light (LIGHT_CHANNEL) is written directly, without interpolation.
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void updateServoIntervals() {
  for (int i = 0; i < NUM_SERVOS; i++) {
    float distance = abs(pulselen[i] - servo_destination[i]);

    if (distance != 0) {
      servo_interval[i] = frame_time / distance;
    } else {
      servo_interval[i] = 0;
    }

    if (distance > SERVO_MOVE_THRESHOLD) {
      servo_destination[i] = pulselen[i];
    }
  }
}

void moveServos() {
  for (int i = 0; i < NUM_SERVOS; i++) {
    if (millis() > lasttime_servo_move[i] + servo_interval[i]) {
      if (pulselen[i] < servo_destination[i]) {
        pulselen[i]++;
      }
      if (pulselen[i] > servo_destination[i]) {
        pulselen[i]--;
      }
      lasttime_servo_move[i] = millis();
    }

    if (pulselen[i] != servo_destination[i]) {
      pwm.setPWM(i, 0, pulselen[i]);
    }
  }

  pwm.setPWM(LIGHT_CHANNEL, 0, servo_destination[LIGHT_CHANNEL]);
}
