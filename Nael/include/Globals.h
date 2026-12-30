// ════════════════════════════════════════════════════════════════════
//  Globals.h — shared declarations for the split-up Nael_performingFanDance
//  firmware (main.cpp + Behaviour.cpp/Xbee.cpp/PlayButton.cpp/TextParser.cpp/
//  MoveRobot.cpp/Actuator.cpp/Stepper.cpp/Servo.cpp/Debug.cpp).
//
//  Each of those .cpp files is its own translation unit, so any state or
//  hardware object shared between them must be `extern`-declared here and
//  defined exactly once (in main.cpp). Function prototypes for the per-file
//  logic are declared here too so main.cpp's setup()/loop() (and the other
//  files) can call them.
// ════════════════════════════════════════════════════════════════════
#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SoftwareSerial.h>
#include <Metro.h>
#include <Bounce2.h>
#include <Adafruit_PWMServoDriver.h>
#include "BasicStepperDriver.h"

#include "Nael.h"

//////////////////////////////// Hardware instances (defined in main.cpp)
extern SoftwareSerial xbeeSerial;
extern Adafruit_PWMServoDriver pwm;
extern BasicStepperDriver stepper;

//////////////////////////////// Metro / Bounce (defined in main.cpp)
extern Metro xbeeMetro;       // checked in loop()
extern Metro frameMetro;      // checked in loop()
extern Metro heartbeatMetro;  // checked in Debug.cpp's debug()
extern Bounce playButton;     // updated in PlayButton.cpp

//////////////////////////////// Global firmware state (defined in main.cpp)
extern byte behaviour;  // BEHAVIOUR_IDLE / BEHAVIOUR_HOME / BEHAVIOUR_DANCE
extern int xbee_command;
extern boolean gotXbeeCommand;

// SD sequence playback
extern File sequenceFile;
extern uint16_t currPacket;
extern bool sequenceFinished;
extern uint8_t incomingPacket[PACKET_BYTES];

// Decoded packet values
extern byte mode;
extern byte a1, a2;  // actuator commands
extern float frame_time;
extern int stepper_target;
extern int servo_destination[NUM_CHANNELS];

// Motion state
extern int pulselen[NUM_CHANNELS];
extern float servo_interval[NUM_CHANNELS];
extern unsigned long lasttime_servo_move[NUM_CHANNELS];
extern int stepper_position;
extern unsigned long lasttime_stepper_move;

extern int heartbeat_counter;

//////////////////////////////// Behaviour.cpp
bool startBehaviour(byte newBehaviour);
void stopBehaviour();
void handleCommand();

//////////////////////////////// Xbee.cpp
void checkXbee();

//////////////////////////////// PlayButton.cpp
void checkPlayButton();

//////////////////////////////// TextParser.cpp
bool openSequence(const char* filename);
void closeSequence();
void textParser();

//////////////////////////////// MoveRobot.cpp
void moveRobot();

//////////////////////////////// Actuator.cpp
void moveActuators();
void stopActuators();

//////////////////////////////// Stepper.cpp
void moveStepper();

//////////////////////////////// Servo.cpp
void updateServoIntervals();
void moveServos();

//////////////////////////////// Debug.cpp
void debug();
void checkSerialCommand();
