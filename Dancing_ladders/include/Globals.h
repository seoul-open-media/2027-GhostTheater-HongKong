// ════════════════════════════════════════════════════════════════════
//  Globals.h — shared declarations for the split-up Dancing_ladders
//  firmware (main.cpp + IMU.cpp/Actuator.cpp/GoLeft.cpp/GoRight.cpp/
//  NeoKey.cpp/Xbee.cpp/Debug.cpp/Display.cpp).
//
//  Each of those .cpp files is its own translation unit, so any state or
//  hardware object shared between them must be `extern`-declared here and
//  defined exactly once (in main.cpp, or in NeoKey.cpp for `debouncers`).
//  Function prototypes for the per-file logic are declared here too so
//  main.cpp's setup()/loop() (and the other files) can call them.
// ════════════════════════════════════════════════════════════════════
#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <Metro.h>
#include <Adafruit_Sensor.h>
#include "SparkFun_BMI270_Arduino_Library.h"
#include <Adafruit_PWMServoDriver.h>
#include "RCB_Display.h"
#include <Adafruit_NeoKey_1x4.h>
#include <seesaw_neopixel.h>
#include <Bounce2.h>

#include "Ladder.h"

//////////////////////////////// Hardware instances (defined in main.cpp)
extern Adafruit_PWMServoDriver pwm;
extern Adafruit_NeoKey_1x4 neokey;
extern BMI270 imu;

//////////////////////////////// Metro used outside of main.cpp
extern Metro printMetro;  // checked in Debug.cpp's debug()

//////////////////////////////// NeoKey debounced buttons (defined in NeoKey.cpp)
extern PredicateDebouncer debouncers[4];

//////////////////////////////// Global firmware state (defined in main.cpp)
extern bool ladder_limit1, ladder_limit2, position_sense;
extern bool left_init_flag, right_init_flag;
extern float angle;
extern byte ladder_state, behaviour, left_state, right_state;
extern int xbee_command, xbee_error;
extern boolean gotXbeeCommand;

extern byte _speed_pwm;
extern byte actuatorPwm;  // speed of actuator 120~255

extern bool postion_sense_check_flag;
extern byte direction;

// Safety auto-stop timer state (see RUN_DURATION in Ladder.h)
extern unsigned long startTime;
extern bool robotRunning;

// Non-blocking MOVE_HOME hold state (see homeHoldMetro in main.cpp)
extern bool homeHoldActive;

//////////////////////////////// IMU.cpp
void setIMU();

//////////////////////////////// Actuator.cpp
void pushActuator();
void pullActuator();
void stopActuator();
void releaseBrakes();

//////////////////////////////// GoLeft.cpp / GoRight.cpp
void goLeft();
void goRight();

//////////////////////////////// NeoKey.cpp
void neoKey();

//////////////////////////////// Xbee.cpp
void checkXbee();

//////////////////////////////// Debug.cpp
void debug();

//////////////////////////////// Display.cpp
void displayInit();
void displaySensorData();
void displayError01();
void displayError02();
void displayError03();
