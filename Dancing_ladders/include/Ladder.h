// ════════════════════════════════════════════════════════════════════
//  Ladder.h — shared declarations for the Dancing_ladders firmware
//  2027 Busan MOCA — Teensy MicroMod (Teensy 4.0 based)
//
//  This project controls ONE physical ladder robot per upload. There are
//  5 physical robots in total; the only thing that changes between them is
//  the calibration data in ladderCalibration() below (brake servo pulse
//  lengths, IMU erect/collapse thresholds, and actuator speeds), which were
//  tuned per-robot in the original Previous_code/DancingLadders sketches
//  (Fin_1_2, Fin_2_1, Fin_3_1, Fin_4_1, Fin_5_1).
//
//  To build/upload for a specific robot, select the matching PlatformIO
//  environment (ladder1 .. ladder5) — see platformio.ini. Each environment
//  simply passes a different -D LADDER_ID=<n> build flag; no source edits
//  are required to switch robots.
// ════════════════════════════════════════════════════════════════════
#pragma once

#include <Arduino.h>

// NOTE: this header intentionally only depends on Arduino.h so it can be
// included cheaply from every .cpp file in this firmware (main.cpp plus
// the per-feature files: IMU.cpp, Actuator.cpp, GoLeft.cpp, GoRight.cpp,
// NeoKey.cpp, Xbee.cpp, Debug.cpp, Display.cpp). Shared runtime state and
// hardware objects (which do need the sensor/display/debouncer library
// headers) live in Globals.h instead — see that file for the `extern`
// declarations shared across translation units. RCB_Display's `display`
// object is declared `extern` in lib/RCB_Display/config.h and defined once
// in lib/RCB_Display/config.cpp for exactly this reason.

#ifndef LADDER_ID
#error "LADDER_ID is not defined. Build using one of the ladder1..ladder5 PlatformIO environments (pio run -e ladder<N>), do not build the generic default."
#endif
#if (LADDER_ID < 1) || (LADDER_ID > 5)
#error "LADDER_ID must be between 1 and 5."
#endif

// ───────────────────────────── Servo (brake) pulse range ─────────────────
#define LEFT_SERVOMIN 200
#define LEFT_SERVOMAX 600
#define RIGHT_SERVOMIN 200
#define RIGHT_SERVOMAX 600
#define LEFT_BRAKE 0
#define RIGHT_BRAKE 1

#define DEBUG 0

// Middle IMU thresholds are identical across all 5 robots; only the
// "fully erected" (1) and "fully collapsed" (4) thresholds are per-robot
// (see ladderCalibration()).
#define IMU_THRESHOLD_2 0.35
#define IMU_THRESHOLD_3 0.45

// ───────────────────────────── Xbee commands ──────────────────────────────
#define COMMAND_HOMEPOSITION 0
#define COMMAND_PLAY_NORMAL_SPEED 1
#define COMMAND_STOP 2
#define COMMAND_PLAY_SLOW_SPEED 3
#define COMMAND_NORMAL_PROFILE 4
#define COMMAND_LOW_PROFILE 5
#define COMMAND_HIGH_PROFILE 6
#define COMMAND_STOP_AT_SENSOR_POSITION 7
#define COMMAND_COLLAPSE 8
#define COMMAND_STAND_UP 9
#define WAITING 10

// ───────────────────────────── Ladder / motion state ──────────────────────
#define ERRECTED 1
#define COLLAPSED 2
#define INBETWEEN 3

#define MOVE_STOP 2
#define MOVE_HOME 3
#define STOP_AT_SENSOR_POSITION 4
#define MOVE 5
#define MOVE_COLLAPSE 6  // COMMAND_COLLAPSE: both brakes released, actuator pushes until ladder_state == COLLAPSED
#define MOVE_STAND_UP 7  // COMMAND_STAND_UP: both brakes released, actuator pulls until ladder_state == ERRECTED

#define LEFT 0
#define RIGHT 1

#define STATE_LEFT_INIT 0
#define STATE_LEFT_CHECK_SENSOR 2
#define STATE_LEFT_ERRECT_SUCCESS 3
#define STATE_GO_LEFT_COLLAPSE 4
#define STATE_LEFT_CHECK_SENSOR_COLLAPSE 6
#define STATE_LEFT_COLLAPSE_SUCCESS 7

#define STATE_RIGHT_INIT 8
#define STATE_RIGHT_CHECK_SENSOR 10
#define STATE_RIGHT_ERRECT_SUCCESS 11
#define STATE_GO_RIGHT_COLLAPSE 12
#define STATE_RIGHT_CHECK_SENSOR_COLLAPSE 14
#define STATE_RIGHT_COLLAPSE_SUCCESS 15

// ───────────────────────────── Pin map (same wiring on every robot) ───────
#define M1_PWM_PIN 2
#define M1_A_PIN 3
#define M1_B_PIN 4

#define M2_PWM_PIN 5
#define M2_A_PIN 6
#define M2_B_PIN 7

#define M3_PWM_PIN 8
#define M3_A_PIN 9
#define M3_B_PIN 22

#define M4_PWM_PIN 23
#define M4_A_PIN 26
#define M4_B_PIN 27

#define LADDER_LIMIT_PIN1 2
#define LADDER_LIMIT_PIN2 3
#define POSITION_SENSE_PIN 4

// 2nd slot: https://drive.google.com/drive/u/0/folders/1DRJ-oebxgBFc9YAN1n-KUtD9KMej5H79
#define ACTUATOR_CONTROL_PIN1 M3_A_PIN
#define ACTUATOR_CONTROL_PIN2 M3_B_PIN

// Safety auto-stop: if a "play" command runs uninterrupted for this long,
// release the brakes, stop the actuator, and halt (screen shows a warning).
#define RUN_DURATION (5UL * 60UL * 1000UL)  // 5 minutes in ms

// ───────────────────────────── Per-robot calibration ──────────────────────
struct LadderCalibration {
  int leftBrakePulse;                     // LEFT_PULSE_LENGTH_FOR_BRAKE
  int rightBrakePulse;                    // RIGHT_PULSE_LENGTH_FOR_BRAKE
  float imuThreshold1;                    // IMU_THRESHOLD_1 (erect cutoff)
  float imuThreshold4;                    // IMU_THRESHOLD_4 (collapse cutoff)
  byte normalSpeedPwm;                    // NORMAL_SPEED_PWM
  byte slowSpeedPwm;                      // SLOW_SPEED_PWM
  unsigned long switchDebounceIntervalMs; // switchMetro interval
};

// Returns the calibration data for LADDER_ID (set via build_flags).
const LadderCalibration& ladderCalibration();
