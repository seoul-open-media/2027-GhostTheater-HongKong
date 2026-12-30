// ════════════════════════════════════════════════════════════════════
//  Nael.h — shared declarations for the Nael_performingFanDance firmware
//  2027 Busan MOCA — Pololu A-Star 32U4 Prime LV microSD
//
//  This project controls ONE physical "Nael" (fan dance) robot per upload.
//  The robot replays two pre-recorded motion sequences stored on the
//  microSD card:
//    r<ID>_start.txt — HOME position sequence (1200 packets)
//    r<ID>_data.txt  — the dance sequence     (5100 packets)
//  Each line is one 39-byte control packet (see TextParser.cpp) that is
//  played back every 50 ms and drives 2 linear actuators (relays), 1
//  stepper motor and 12 servos (PCA9685) + 1 light channel.
//
//  The robot id (default 6, matching the original r6_*.txt data files and
//  Previous_code/Nael/Nael03) is selected at build time with the
//  NAEL_ROBOT_ID build flag — see platformio.ini.
// ════════════════════════════════════════════════════════════════════
#pragma once

#include <Arduino.h>

// NOTE: this header intentionally only depends on Arduino.h so it can be
// included cheaply from every .cpp file in this firmware (main.cpp plus
// the per-feature files: Xbee.cpp, TextParser.cpp, MoveRobot.cpp,
// Actuator.cpp, Stepper.cpp, Servo.cpp, PlayButton.cpp, Debug.cpp).
// Shared runtime state and hardware objects (which do need the library
// headers) live in Globals.h instead.

#ifndef NAEL_ROBOT_ID
#error "NAEL_ROBOT_ID is not defined. Build using the nael6 PlatformIO environment (pio run -e nael6)."
#endif

#define NAEL_STR_(x) #x
#define NAEL_STR(x) NAEL_STR_(x)

#define DEBUG 0

// ───────────────────────────── Xbee commands ─────────────────────────────
#define COMMAND_HOMEPOSITION 0
#define COMMAND_PLAY_SEQUENCE 1
#define COMMAND_STOP 2

// Xbee packet: 255, robot id, command, + 25 unused bytes = 28 bytes total.
#define XBEE_START_BYTE 255
#define XBEE_PACKET_BYTES 28
#define XBEE_BAUD 9600

// ───────────────────────────── Behaviours ────────────────────────────────
#define BEHAVIOUR_IDLE 0   // nothing is playing (actuators stopped)
#define BEHAVIOUR_HOME 1   // playing r<ID>_start.txt
#define BEHAVIOUR_DANCE 2  // playing r<ID>_data.txt

// ───────────────────────────── SD card sequences ─────────────────────────
#define SD_CS_PIN 4
#define HOME_FILE "r" NAEL_STR(NAEL_ROBOT_ID) "_start.txt"
#define DANCE_FILE "r" NAEL_STR(NAEL_ROBOT_ID) "_data.txt"

// One text line = 39 numbers separated by spaces:
//   [0]     255 (start marker)      [1] mode           [2] robot id
//   [3..4]  frame time t            [5] actuator 1     [6] actuator 2
//   [7..8]  stepper target          [9..38] 15 servo/light targets (hi, lo)
// 16-bit values are encoded as hi * 255 + lo.
#define PACKET_BYTES 39
#define PACKET_START_MARK 255
#define PACKET_LINE_MAX 128  // longest line in the data files is 109 chars

// ───────────────────────────── Timing ────────────────────────────────────
#define FRAME_INTERVAL 50       // ms between SD packets
#define XBEE_INTERVAL 100       // ms between Xbee polls
#define HEARTBEAT_INTERVAL 1000  // ms between heartbeat prints
#define BUTTON_DEBOUNCE 100      // ms

// ───────────────────────────── Play button ───────────────────────────────
#define PLAY_BUTTON 12  // active LOW, INPUT_PULLUP

// ───────────────────────────── Xbee (SoftwareSerial) ─────────────────────
#define XBEE_RX_PIN 10
#define XBEE_TX_PIN 11

// ───────────────────────────── Actuators (relays) ────────────────────────
// A1: standing actuator -> R1, R2
// A2: standing actuator -> R3, R4
#define RELAY1_PIN A0
#define RELAY2_PIN A1
#define RELAY3_PIN 8
#define RELAY4_PIN 9

// Actuator command values found in the packet
#define ACTUATOR_UP 0
#define ACTUATOR_STOP 1
#define ACTUATOR_DOWN 2
// any other value -> both relays HIGH (brake)

// ───────────────────────────── Stepper (A-Star 32U4) ─────────────────────
#define STEPPER_DIR_PIN 6
#define STEPPER_STEP_PIN 5
#define MOTOR_STEPS 200
#define RPM 120
#define MICROSTEPS 32
#define STEPPER_DEFAULT_POSITION 5000  // step counter value at boot
#define STEPPER_INTERVAL 1             // ms between single steps

// ───────────────────────────── Servos (PCA9685) ──────────────────────────
#define PWM_FREQ 60
#define NUM_SERVOS 12         // channels 0..11 are interpolated servos
#define NUM_CHANNELS 15       // channels carried by a packet
#define LIGHT_CHANNEL 13      // written directly, not interpolated
#define SERVO_MOVE_THRESHOLD 300  // jumps bigger than this are ignored
