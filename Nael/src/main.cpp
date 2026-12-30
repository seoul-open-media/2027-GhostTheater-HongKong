// ════════════════════════════════════════════════════════════════════
//  main.cpp  —  2027 Busan MOCA — Nael_performingFanDance
//  Pololu A-Star 32U4 Prime LV microSD
//
//  Firmware for the "Nael" fan-dance robot. Ported from the original
//  Arduino IDE sketch (Previous_code/Nael/Nael03 + moveRobot / textParser /
//  xbee tabs). The robot plays back motion sequences stored on the microSD
//  card (r<ID>_start.txt = home position, r<ID>_data.txt = dance) and is
//  started/stopped by an Xbee command or the play button.
//
//  The robot id is selected at build time by the NAEL_ROBOT_ID build flag
//  (see platformio.ini and Nael.h).
// ════════════════════════════════════════════════════════════════════

//  This file only holds hardware/global-state instances plus setup() and
//  loop(); the per-feature logic lives in its own translation unit
//  (mirroring the original Arduino IDE .ino tabs), sharing state via
//  Globals.h:
//    Behaviour.cpp  — startBehaviour()/stopBehaviour()/handleCommand()
//    Xbee.cpp       — checkXbee()
//    PlayButton.cpp — checkPlayButton()
//    TextParser.cpp — openSequence()/closeSequence()/textParser()
//    MoveRobot.cpp  — moveRobot() (packet decode + motion update)
//    Actuator.cpp   — moveActuators()/stopActuators()
//    Stepper.cpp    — moveStepper()
//    Servo.cpp      — updateServoIntervals()/moveServos()
//    Debug.cpp      — debug()/checkSerialCommand()
#include "Globals.h"

//////////////////////////////// Instances
SoftwareSerial xbeeSerial(XBEE_RX_PIN, XBEE_TX_PIN);
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();
BasicStepperDriver stepper(MOTOR_STEPS, STEPPER_DIR_PIN, STEPPER_STEP_PIN);

//////////////////////////////// Metro (periodic-check timers)
Metro xbeeMetro = Metro(XBEE_INTERVAL);
Metro frameMetro = Metro(FRAME_INTERVAL);
Metro heartbeatMetro = Metro(HEARTBEAT_INTERVAL);

//////////////////////////////// Debouncer
Bounce playButton = Bounce();

////////////////////////////////////////// Global state
byte behaviour = BEHAVIOUR_IDLE;
int xbee_command = 0;
boolean gotXbeeCommand = false;

File sequenceFile;
uint16_t currPacket = 0;
bool sequenceFinished = false;
uint8_t incomingPacket[PACKET_BYTES] = { 0 };

byte mode = 0;
byte a1 = 0;
byte a2 = 0;
float frame_time = 0;
int stepper_target = STEPPER_DEFAULT_POSITION;
int servo_destination[NUM_CHANNELS] = { 0 };

// Servo pulse lengths at boot (channels 0..11 = servos, 13 = light)
int pulselen[NUM_CHANNELS] = { 311, 380, 345, 395, 410, 380, 375, 484, 354, 375, 375, 375, 375, 2047, 0 };
float servo_interval[NUM_CHANNELS] = { 0 };
unsigned long lasttime_servo_move[NUM_CHANNELS] = { 0 };
int stepper_position = STEPPER_DEFAULT_POSITION;
unsigned long lasttime_stepper_move = 0;

int heartbeat_counter = 0;

////////////////////////////////////////// Setup
void setup() {
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  pinMode(RELAY3_PIN, OUTPUT);
  pinMode(RELAY4_PIN, OUTPUT);
  stopActuators();

  playButton.attach(PLAY_BUTTON, INPUT_PULLUP);
  playButton.interval(BUTTON_DEBOUNCE);

  stepper.begin(RPM, MICROSTEPS);

  Serial.begin(115200);
  xbeeSerial.begin(XBEE_BAUD);
  delay(2000);

  Serial.print("Initializing SD card...");
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("initialization failed!");
    while (1) {
    }
  }
  Serial.println("initialization done.");

  pwm.begin();
  pwm.setPWMFreq(PWM_FREQ);
  delay(100);

  for (int i = 0; i < NUM_SERVOS; i++) {
    pwm.setPWM(i, 0, pulselen[i]);
  }

  Serial.println("end setup");

  // Move to the home position on boot.
  startBehaviour(BEHAVIOUR_HOME);
}

////////////////////////////////////////// Loop
void loop() {
  debug();
  checkSerialCommand();
  checkPlayButton();

  if (xbeeMetro.check() == 1) {
    checkXbee();
  }

  if (gotXbeeCommand) {
    handleCommand();
  }

  if (behaviour != BEHAVIOUR_IDLE) {
    if (frameMetro.check() == 1) {
      textParser();  // read the next 39-byte packet from the SD card
    }
    moveRobot();
  }
}
