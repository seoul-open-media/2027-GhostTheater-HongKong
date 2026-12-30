/*
- Xbee transparent mode
- Xbee baudrate 57600


  DCDC converter1 : 6.4v
  DCDC converter2 : 6.6v, break servo(15, 16)
*/
#include <Wire.h>
//#include <i2c_driver_wire.h>
#include <Arduino.h>
#include <BasicStepperDriver.h>
#include <Metro.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <Adafruit_PWMServoDriver.h>
//#include <SparkFun_BMI270_Arduino_Library.h>
#include <EEPROM.h>
#include <SPI.h>
#include <SD.h>
#include <MeanFilterLib.h>
#include "RCB_Display.h"
#include <Adafruit_NeoKey_1x4.h>
#include <seesaw_neopixel.h>
#include <Bounce2.h>
#include <elapsedMillis.h>

//  A1 : standing actuator --> R1, R2
//  A2 : standing actuator --> R3, R4
//#define RELAY1_pin A0  //  --> control board C4
//#define RELAY2_pin A1  //  --> control board C3
//#define RELAY3_pin 8 // --> control board C2
//#define RELAY4_pin 9 // --> control board C1

#define DEBUG 0
#define HWSERIAL Serial1
#define xbeeSerial Serial2
#define qCalAddr 0     // EEPROM qCal address
#define qCalAddr1 100  // EEPROM qCal address1

#define IMU_UPPER_THRESHOLD 0.37  // Ladder IMU
#define IMU_LOWER_THRESHOLD 0.7
//actuatorMode
#define SENSOR_MODE 0
#define ANGLE_SWITCH_MODE 1

// Command
#define COMMAND_START_JOURNEY 0
#define COMMAND_STOP 1
#define COMMAND_SING_BAWISEOM 2
#define WAITING 3
#define COMMAND_START_JOURNEY_BACKWARDS 4

// Ladder state
#define ERRECTED 1
#define COLLAPSED 2
#define INBETWEEN 3

// behaviour
#define MOVE_LEFT 0
#define MOVE_RIGHT 1
#define MOVE_STOP 2
#define MOVE_HOME 3
#define STOP_AT_SENSOR_POSITION 4

// Go RIGHT state
#define STATE_RIGHT_INIT 8
//#define STATE_RIGHT_CHECK_LIMIT_SWITCH1 9
#define STATE_RIGHT_CHECK_SENSOR 10
#define STATE_RIGHT_ERRECT_SUCCESS 11
#define STATE_GO_RIGHT_COLLAPSE 12
//#define STATE_RIGHT_CHECK_LIMIT_SWITCH2 13
#define STATE_RIGHT_CHECK_SENSOR_COLLAPSE 14
#define STATE_RIGHT_COLLAPSE_SUCCESS 15

///////////////////////////////////////////// Pin configuration
// https://drive.google.com/drive/u/0/folders/1DRJ-oebxgBFc9YAN1n-KUtD9KMej5H79
#define M1_PWM_PIN 2
#define M1_A_PIN 3
#define M1_B_PIN 4
#define M2_PWM_PIN 5
#define M2_A_PIN 6
#define M2_B_PIN 7
// #define M3_PWM_PIN 8
// #define M3_A_PIN 9
// #define M3_B_PIN 22
// #define M4_PWM_PIN 23
// #define M4_A_PIN 26
// #define M4_B_PIN 27


#define M3_PWM_PIN 23
#define M3_A_PIN 26
#define M3_B_PIN 27


#define POSITION_SENSE_PIN 4
#define ANGLE_SWITCH_PIN 5

#define ACTUATOR_CONTROL_PIN1 M3_A_PIN
#define ACTUATOR_CONTROL_PIN2 M3_B_PIN

// #define ACTUATOR_CONTROL_PIN1 M4_A_PIN
// #define ACTUATOR_CONTROL_PIN2 M4_B_PIN

#define DIR 29    // stepper direction pin
#define STEP 28   // stepper step pin
#define DIR1 33   // stepper direction pin
#define STEP1 32  // stepper step pin

int FRONT_BRAKE = 15;  // 2nd rail
int REAR_BRAKE = 14;
////////////////////////////////////////////////////////////

//////////////////////////////
#define SET_DEFAULT_VALUE 0
#define SEND_SONG_INFO 1
#define FINAL_RESULT 2
#define EXCHANGE_FINISH 3

#define BOWCOUNT 1
////////////////////////////////////////// toRobot_message
#define BOW 1
#define RockIsland 2
#define RobotMaster 3

////////////////////////////////////////////////// Servo
#define SERVOMIN 200              // this is the 'minimum' pulse length count (out of 4096)
#define SERVOMAX 280              // this is the 'maximum' pulse length count (out of 4096)
#define servo_move_threshold 300  // to prevent abrupt movement
// stepper
#define RPM 120
#define MICROSTEPS 32
#define PULSE_LENGTH_FOR_BRAKE 600  ///////////////////////////////////////////// set this value after calibration

/////////////////////////////////////////////////////////

///////////////////////////////////////////////// Stepper

#define min_step_count 0
#define max_step_count 23000
#define stepper_default_position 5000  // ADULT DEFAULT POSITION (0~23000)

//////////////////////////////////////////////// Packet?
#define TOTAL_NUM_PACKET_BOW 700         //running time: 35s //1packet per every 50ms
#define TOTAL_NUM_PACKET_ROCK 7500       //running time: 375s //1packet per every 50ms
#define TOTAL_NUM_PACKET_ROCK_LEFT 7700  //running time: 385s //1packet per every 50ms
#define TOTAL_NUM_BYTE 39


/////////////////////////////////////////////////////////////////// Gloabl variables
bool isStopped = false;

byte xbee_command, xbee_error = 0;
boolean gotXbeeCommand = false;
boolean isPlaying = true;
boolean isWaitSeconds = false;
///////////////////////////////////// Ladder
bool ladder_limit1, ladder_limit2, position_sense = 1;
bool left_init_flag, right_init_flag = true;
float angle = 0;
byte ladder_state, behaviour, left_state, right_state = 0;
int16_t actuatorPwm = 255;
////////////////////////////////////////////

// variables to store control data
byte Mode, r_id, a1, a2, e1, e2 = 0;
byte r_id_1, a1_1, a2_1 = 0;

int st1, st1_1 = 6000;
const int servo_default[15] = { 311, 380, 345, 395, 410, 380, 375, 484, 354, 375, 375, 375, 375, 2047, 0 };  // servo
int servo_destination[15] = { 311, 380, 345, 395, 410, 380, 375, 484, 354, 375, 375, 375, 375, 2047, 0 };    // servo
int servo_destination1[15] = { 311, 380, 345, 395, 410, 380, 375, 484, 354, 375, 375, 375, 375, 2047, 0 };   // servo
//int scaled_servo_destination[13] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // mapped version (Servomin, Max)

int pulselen[15] = { 311, 380, 345, 395, 410, 380, 375, 484, 354, 375, 375, 375, 375, 2047, 0 };   // servo motor position
int pulselen1[15] = { 311, 380, 345, 395, 410, 380, 375, 484, 354, 375, 375, 375, 375, 2047, 0 };  // servo motor position

// our servo # counter
uint8_t servonum = 0;

///////////////////////////////////// time variables
unsigned long lasttime_servo_move[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
unsigned long lasttime_servo_move1[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
unsigned long lasttime_stepper_move = 0;
unsigned long lasttime_stepper_move1 = 0;
float t, t_1 = 0;                                                             // time
float servo_interval[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };   //ms.
float servo_interval1[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  //ms.
////////////////////////////////// stepper variables
int MOTOR_STEPS = 200;

int stepper_interval = 1;  //ms.

int bno_destination, bno1_destination = 0;
int step_size, step_size1 = -1;  // hand up

int step_counter, step_counter1 = 0;  // VARIABLE TO STORE STEPPER STEP

/////////////////////////////////////// SD variables
File myFile, myFile1;

const char* filename[4] = { "bow_r.txt", "bow_l.txt", "bawison_r.txt", "bawison_l.txt" };
uint16_t currPacket, currPacket1 = 0;
uint8_t incomingPacket[TOTAL_NUM_BYTE];
uint8_t incomingPacket1[TOTAL_NUM_BYTE];
unsigned long lastMillis, lastMillisWait;

//Serial
volatile bool serialState = 0;
int action = 0;
int serToAct = 0;

///////////////////////////////////// BNO055
int bno_int, bno1_int = 0;
float bno_z, bno1_z, ebimu_y, mean_bno, mean_bno1 = 0;
uint8_t bnoSystem, bnoGyro, bnoAccel, bnoMag;
uint8_t bnoSystem1, bnoGyro1, bnoAccel1, bnoMag1;
float previous_value01 = 0.0;
float previous_value02 = 0.0;
// Check I2C device address and correct line below (by default address is 0x29 or 0x28)
//                                   id, address
//////////////////////////Other Grobal vaules
uint8_t serialType, actionType = 0;
uint16_t bowCount = 0;
boolean serial_flag, isAutoPlay = false;
byte r_data[3];
byte actuatorMode = SENSOR_MODE;
byte angleState = 1;  // 1-> collapsed
////////////////////////// Xbee
int address_Xbee[19][8] = {
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0x2F, 0x7B },  // Coordinator
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xA7, 0x0F },  // router1, Ladder1
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xE6, 0x77 },  // router2, Ladder2
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xB7, 0x3D },  // router3, Ladder3
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xB1, 0xFD },  // router4, Ladder4
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xAE, 0x15 },  // router5, Ladder5
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xAF, 0xCA },  // router6, Nael
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0x2D, 0x6C },  // router7, How to stand up
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xB5, 0xCD },  // router8, Ochetuji
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xB7, 0xBB },  // router9, Jangseung
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xF6, 0xC8 },  // router10, GF3
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xAE, 0x67 },  // router11, Fog Screen
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xF8, 0x96 },  // router12, Fan Lighting
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0x57, 0x75 },  // router13, Sensor1
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0x30, 0xDE },  // router14, Sensor2
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xB8, 0x16 },  // router15, Sensor3
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0x2F, 0x1E },  // router16, Sensor4
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0xEB, 0xeB },  // router17, Sensor5
  { 0, 0x13, 0xA2, 0, 0x41, 0xc2, 0x39, 0xC7 }   // router18, Sensor6
};
///////////////////////////////////////////////// Instances
Adafruit_NeoKey_1x4 neokey;
//BMI270 bmi270;
//uint8_t i2cAddress = BMI2_I2C_PRIM_ADDR; // 0x68
Adafruit_BNO055 bno = Adafruit_BNO055(55, BNO055_ADDRESS_A, &Wire);
Adafruit_BNO055 bno1 = Adafruit_BNO055(56, BNO055_ADDRESS_B, &Wire);
MeanFilter<float> meanBno(8);
MeanFilter<float> meanBno1(8);

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x7F);   // address of U3
Adafruit_PWMServoDriver pwm1 = Adafruit_PWMServoDriver(0x7E);  // address of U4
BasicStepperDriver stepper(MOTOR_STEPS, DIR, STEP);
BasicStepperDriver stepper1(MOTOR_STEPS, DIR1, STEP1);
//////////////////////////////////Metro instance
Metro xbeeMetro = Metro(10);
Metro bnoMetro = Metro(100);  // 250
//Metro bmiMetro = Metro(100);
Metro neoKeyMetro = Metro(100);
Metro switchMetro = Metro(100);
Metro printMetro = Metro(500);
Metro displayMetro = Metro(1000);
Metro angleSwitchMetro = Metro(7000);
Metro startPositionMetro = Metro(15000);
Metro moveRobotMetro = Metro(50);
//////////////////////////////////Elapsedmillis
elapsedMillis bmi0TimeElapsed, positionSwitchCheckTimer, bowPauseTimer, sentXbeeCommandTimer, bnoChangeEllapse01, bnoChangeEllapse02 = 0;
elapsedMillis startBawiseomTimer = 600000;
///////////////////////////// Debouncer instance
Bounce position_sense_switch_debounce = Bounce();

////////////////////////////////////////////////////// Neokey -> Wire1
//-----------neoKey-----------------------------
boolean keyPressed[4] = { false, false, false, false };
boolean lastKeyState[4] = { false, false, false, false };
uint8_t neoKeyNum = 0;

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

// instantiate the PrediateDebouncer objects
PredicateDebouncer debouncers[4] = { PredicateDebouncer(&key_A_predicate, 5),
                                     PredicateDebouncer(&key_B_predicate, 5),
                                     PredicateDebouncer(&key_C_predicate, 5),
                                     PredicateDebouncer(&key_D_predicate, 5) };


/////////////////////// Prototypes to escape compile errors
//void displayInit();
//void setBMI270();
//void displayError01();
//void displayError02();
//void displayError04();

/////////////////////////////////////////////////////////// Start of Setup

void setup() {

  pinMode(ACTUATOR_CONTROL_PIN1, OUTPUT);
  pinMode(ACTUATOR_CONTROL_PIN2, OUTPUT);
  pinMode(ANGLE_SWITCH_PIN, INPUT_PULLUP);
  position_sense_switch_debounce.attach(POSITION_SENSE_PIN, INPUT_PULLUP);
  position_sense_switch_debounce.interval(5);

  Serial.begin(115200);
  xbeeSerial.begin(9600);  // Serial port for Xbee
  Wire.begin();
  Wire1.begin();
  // Wire1.setClock(400000);
  Wire.setClock(50000);  //Increase I2C clock speed to 100kHz
  Wire.setTimeout(3000);


  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    while (1)
      ;
  }
  delay(1000);

  display.setTextColor(SSD1306_WHITE);  // Draw white text
  display.cp437(true);                  // Use full 256 char 'Code Page 437' font
  delay(500);
  displayInit();

  ////////////////////////////////////////////////////////////////// IMU
  //////////////////////////////////////BMI270 (I2C1)

  //  while (bmi270.beginI2C(i2cAddress) != BMI2_OK)
  //  {
  //    // Not connected, inform user
  //    Serial.println("Error: BMI270 not connected, check wiring and I2C address!");
  //
  //    // Wait a bit to see if connection is established
  //    delay(1000);
  //  }
  //  Serial.println("BMI270 connected!");
  //  setBMI270(); // filtering

  ///////////////////////////////////// BNO055 (I2C0)
  // // if (!bno.begin(bno.OPERATION_MODE_NDOF_FMC_OFF)) {
  //if (!bno.begin(0X0B)) {
  if (!bno.begin(Adafruit_BNO055::OPERATION_MODE_NDOF)) {
    Serial.print("BNO055_R not detected");
    initDisplay();
    displayError01();
    while (1)
      ;
  }
  bno.setExtCrystalUse(true);
  // if (!bno1.begin(bno.OPERATION_MODE_NDOF_FMC_OFF)) {
  //if (!bno1.begin(0X0B)) {
  if (!bno1.begin(Adafruit_BNO055::OPERATION_MODE_NDOF)) {
    Serial.print("BNO055_L not detected");
    initDisplay();
    displayError02();
    while (1)
      ;
  }
  bno1.setExtCrystalUse(true);
  delay(1000);

  adafruit_bno055_offsets_t offsets;
  EEPROM.get(qCalAddr, offsets);  // read qCal from EEPROM and print values
  bno.setSensorOffsets(offsets);

  adafruit_bno055_offsets_t offsets1;
  EEPROM.get(qCalAddr1, offsets1);  // read qCal from EEPROM and print values
  bno1.setSensorOffsets(offsets1);

  /////////////////////////////////////////////////////////////// Neokey

  if (neokey.begin(0x30)) {  // begin with I2C address, default is 0x30
    // enter configuration mode
    Serial.println("NeoKey started!");
  } else {
    Serial.println("NeoKey not Detected");
    while (1)
      ;
  }


  /////////////////////////////////////////////////////////////// SD
  Serial.print("Initializing SD card...");
  if (!SD.begin(10)) {
    Serial.println("initialization failed!");
    displayError04();
    while (1)
      ;
  }
  Serial.println("initialization done.");

  //  myFile = SD.open(filename[0]);
  //  if (myFile) {
  //    Serial.print("success opening ");
  //    Serial.println(filename[0]);
  //  } else {
  //    // if the file didn't open, print an error:
  //    Serial.print("error opening ");
  //    Serial.println(filename[0]);
  //  }
  //  delay(100);
  //
  //  myFile1 = SD.open(filename[1]);
  //  if (myFile1) {
  //    Serial.print("success opening ");
  //    Serial.println(filename[1]);
  //  } else {
  //    // if the file didn't open, print an error:
  //    Serial.print("error opening ");
  //    Serial.println(filename[1]);
  //  }
  //  delay(100);

  pullActuator();

  ////////////////////////////////////////////////////////////// Stepper/Servo
  /////////////////////////////////////// Stepper
  stepper.begin(RPM, MICROSTEPS);
  stepper1.begin(RPM, MICROSTEPS);
  /////////////////////////////////////// Servo
  pwm.begin();
  pwm1.begin();
  pwm.setPWMFreq(60);  // Analog servos run at ~60 Hz updates  /// maybe this can affect led flickering problem:
  pwm1.setPWMFreq(60);

  ///////////////////////////////////////// Setup Default Position
  step_counter = stepper_default_position;   // resets to adult default position
  step_counter1 = stepper_default_position;  // resets to adult default position
                                             /*
  while (startPositionMetro.check() == 0) {

    if (bnoMetro.check() == 1) {
      sensors_event_t event;
      sensors_event_t event1;
      bno.getEvent(&event);
      bno1.getEvent(&event1);
      if (event.orientation.z != 0) bno_z = -event.orientation.z;
      if (event1.orientation.z != 0) bno1_z = -event1.orientation.z;
      mean_bno = meanBno.AddValue(bno_z);
      mean_bno1 = meanBno1.AddValue(bno1_z);
    }

    bno_destination = map(st1, 0, 23000, -90, 240);
    bno_int = round(bno_z);
    if (bno_int > bno_destination + 5) {
      step_size = -1;
    } else if (bno_int < bno_destination - 5) {
      step_size = 1;
    } else {
      step_size = 0;
    }

    bno1_destination = map(st1_1, 0, 23000, -90, 240);
    bno1_int = round(bno1_z);
    if (bno1_int > bno1_destination + 5) {
      step_size1 = -1;
    } else if (bno1_int < bno1_destination - 5) {
      step_size1 = 1;
    } else {
      step_size1 = 0;
    }


    if (millis() > lasttime_stepper_move + stepper_interval) {
      if (step_size != 0)stepper.move(step_size);
      if (step_size1 != 0)stepper1.move(step_size1);

      lasttime_stepper_move = millis();
      step_counter = step_counter + step_size;
      step_counter1 = step_counter1 + step_size1;
      //  stepper.enable();
      // Serial.print("step_counter = ");
      //  Serial.println(step_counter);
    }


    for (int i = 0; i < 12; i++) {

      ////////////////////////////////// set Servo pwm

      if (millis() > lasttime_servo_move[i] + servo_interval[i]) {

        //scaled_servo_destination[i] = map (servo_destination[i], 0, 254, SERVOMIN, SERVOMAX);
        //Serial.println(scaled_servo_destination[0]);
        //Serial.println(scaled_s1);
        if (pulselen[i] < servo_destination[i]) pulselen[i]++;
        if (pulselen[i] > servo_destination[i]) pulselen[i]--;
        lasttime_servo_move[i] = millis();
        //  pwm.setPWM(i, 0, pulselen[i]);

      }
      if (pulselen[i] != servo_destination[i]) {
        pwm.setPWM(i, 0, pulselen[i]);  /////////////////////// this is good!
      }

    }

    for (int i = 0; i < 10; i++) {

      ////////////////////////////////// set Servo pwm

      if (millis() > lasttime_servo_move1[i] + servo_interval1[i]) {

        //scaled_servo_destination[i] = map (servo_destination[i], 0, 254, SERVOMIN, SERVOMAX);
        //Serial.println(scaled_servo_destination[0]);
        //Serial.println(scaled_s1);
        if (pulselen1[i] < servo_destination1[i]) pulselen1[i]++;
        if (pulselen1[i] > servo_destination1[i]) pulselen1[i]--;
        lasttime_servo_move1[i] = millis();
        //  pwm.setPWM(i, 0, pulselen[i]);

      }
      if (pulselen1[i] != servo_destination1[i]) {
        pwm1.setPWM(i, 0, pulselen1[i]);  /////////////////////// this is good!
      }

    }
  }
*/
  checkXbee();
  delay(100);
  Serial2.clear();
  while (Serial2.available()) Serial2.read();

  // Serial.println("Start Journey");
  // right_init_flag = true;
  // right_state = STATE_RIGHT_INIT;
  // behaviour = MOVE_RIGHT;

  // isPlaying = false;
  // isWaitSeconds = false;
  // serial_flag = true;
  // serialType = BOW;
  actuatorMode = ANGLE_SWITCH_MODE;
  xbee_command = COMMAND_START_JOURNEY;

  // Serial2.clear();
  // while (Serial2.available())Serial2.read();

  behaviour = MOVE_STOP;
  // stop GF2
  isPlaying = false;
  if (myFile) myFile.close();
  if (myFile1) myFile1.close();


  Serial.println("End of Setup");
}

////////////////////////////////////////////////////////////////// LOOP
void loop() {
  if (neoKeyMetro.check() == 1) {
    neoKey();
  }
  // serialEvent();
  // Command
  if (xbeeMetro.check() == 1) {
    checkXbee();
    if (gotXbeeCommand == true) {
      switch (xbee_command) {
        case COMMAND_START_JOURNEY:
          Serial.println("Start Journey");
          right_init_flag = true;
          right_state = STATE_RIGHT_INIT;
          behaviour = MOVE_RIGHT;

          if (myFile) myFile.close();
          if (myFile1) myFile1.close();
          delay(1000);
          isPlaying = true;
          isWaitSeconds = false;
          serial_flag = true;
          serialType = BOW;
          FRONT_BRAKE = 15;  // 2nd rail
          REAR_BRAKE = 14;
          break;

        case COMMAND_STOP:
          // stop ladder
          behaviour = MOVE_STOP;
          // stop GF2
          isPlaying = false;
          if (myFile) myFile.close();
          if (myFile1) myFile1.close();
          delay(1000);
          // send DWM1000 message
          // sendAdaptor(0);
          break;


        case COMMAND_SING_BAWISEOM:
          behaviour = MOVE_STOP;

          if (myFile) myFile.close();
          if (myFile1) myFile1.close();
          delay(1000);
          isPlaying = true;
          isWaitSeconds = true;
          serial_flag = true;
          serialType = RockIsland;
          break;

        case COMMAND_START_JOURNEY_BACKWARDS:
          Serial.println("Start Journey");
          right_init_flag = true;
          right_state = STATE_RIGHT_INIT;
          behaviour = MOVE_RIGHT;

          if (myFile) myFile.close();
          if (myFile1) myFile1.close();
          delay(1000);
          isPlaying = true;
          isWaitSeconds = false;
          serial_flag = true;
          serialType = BOW;
          FRONT_BRAKE = 14;  // 2nd rail
          REAR_BRAKE = 15;

        default:
          break;
      }
      gotXbeeCommand = false;
    }
  }



  if (bnoMetro.check() == 1) {
    float value01, value02;
    sensors_event_t event;
    sensors_event_t event1;

    // 1번 센서 읽기 시도
    bool success01 = bno.getEvent(&event);
    if (success01) {
      value01 = event.orientation.z;
      bno_z = -value01;
      bnoChangeEllapse01 = 0;  // 정상일 때 타이머 초기화
    } else {
      Serial.println("BNO01 Read Failed - Re-initializing...");
      bno.begin(Adafruit_BNO055::OPERATION_MODE_NDOF);  // 실패 시 재시작
    }

    // 2번 센서 읽기 시도
    bool success02 = bno1.getEvent(&event1);
    if (success02) {
      value02 = event1.orientation.z;
      bno1_z = -value02;
      bnoChangeEllapse02 = 0;
    } else {
      Serial.println("BNO02 Read Failed - Re-initializing...");
      bno1.begin(Adafruit_BNO055::OPERATION_MODE_NDOF);
    }




    /////////////////////////////////////////////////////////////BNO error routine, if the sensor is the same number for 3sec., stop everything and give error message.



    if (value01 != previous_value01) bnoChangeEllapse01 = 0;
    if (value02 != previous_value02) bnoChangeEllapse02 = 0;
    if (bnoChangeEllapse01 > 5000) {
      // display error
      display.clearDisplay();
      display.setCursor(0, 0);
      display.setTextSize(1);
      display.print("BNO01 Error");
      display.display();

      // go to stop position
      realeaseBrakes();
      pullActuator();
      delay(15000);
      // move stop

      while (1)
        ;
    }

    if (bnoChangeEllapse02 > 5000) {
      // display error
      display.clearDisplay();
      display.setCursor(0, 0);
      display.setTextSize(1);
      display.print("BNO02 Error");
      display.display();

      // go to stop position
      realeaseBrakes();
      pullActuator();
      delay(15000);
      // move stop

      while (1)
        ;
    }



    previous_value01 = value01;
    previous_value02 = value02;
    ////////////////////////////////////////////////////////////////
  }



  if (switchMetro.check() == 1) {

    position_sense_switch_debounce.update();
    position_sense = position_sense_switch_debounce.read();
    //////////////////////////////// If it senses the position, play bawiseom
    if (position_sense == 0 && sentXbeeCommandTimer > 10000 && startBawiseomTimer > 600000) {
      sentXbeeCommandTimer = 0;
      startBawiseomTimer = 0;
      behaviour = MOVE_STOP;
      if (myFile) myFile.close();
      if (myFile1) myFile1.close();
      isPlaying = true;
      isWaitSeconds = true;
      serial_flag = true;
      serialType = RockIsland;

      int xbee_id = 0;
      char xbee_command = 8;
      for (int i = 0; i < 1; i++) {
        sendCommand(xbee_id, xbee_command + 48);
        delay(100);
      }
    }
  }

  if (angleSwitchMetro.check() == 1) {
    angleState = digitalRead(ANGLE_SWITCH_PIN);  // 0 -> errected, 1 -> collapsed
  }

  if (actuatorMode == SENSOR_MODE) {
    //    if (bmiMetro.check() == 1) {
    //      bmi270.getSensorData();
    //      angle = bmi270.data.accelY;
    //
    //      if (angle == 0) {
    //        bmi270.beginI2C(i2cAddress);
    //
    //      } else {
    //        bmi0TimeElapsed = 0;
    //      }
    //      if ( bmi0TimeElapsed > 1000) {
    //        actuatorMode = ANGLE_SWITCH_MODE;
    //      } else {
    //        actuatorMode = SENSOR_MODE;
    //      }
    //
    //      if ( angle < IMU_UPPER_THRESHOLD ) {
    //        ladder_state = ERRECTED;
    //      } else if (angle >= IMU_UPPER_THRESHOLD && angle <= IMU_LOWER_THRESHOLD) {
    //        ladder_state = INBETWEEN;
    //        //Serial.println("INBETWEEN");
    //      } else {
    //        ladder_state = COLLAPSED;
    //        //Serial.println("COLLAPSED");
    //      }
    //    }
  } else {
    if (angleState == 0) {
      ladder_state = ERRECTED;
    } else {
      ladder_state = COLLAPSED;
    }
  }


  switch (behaviour) {
    case MOVE_LEFT:
      // goLeft();

      break;

    case MOVE_RIGHT:
      isStopped = false;  // 움직일 때는 다시 플래그 해제
      goRight();

      break;

    case MOVE_STOP:

      if (!isStopped) {
        realeaseBrakes();
        pullActuator();
        isStopped = true;  // 한 번만 실행되도록 설정
      }

      break;



    default:
      break;
  }

  analogWrite(M3_PWM_PIN, actuatorPwm);

  if (displayMetro.check() == 1) displaySensorData();
  debug();

  //////////////////////////////////////////////////////////////////////


  if (isPlaying) {

    /////////////////////////////////////////// Wait if it's Bawiseom
    if (isWaitSeconds) {
      if (millis() - lastMillisWait > 13000) {
        lastMillisWait = millis();
        isWaitSeconds = false;
        sendAdaptor(serialType);
        // Serial.println("send song play");
      }
    }

    //    if(isAutoPlay) autoPlay();
    ////////////////////////////////////////// Open data files from SD card
    if (serial_flag) {
      serial_flag = false;
      //      Serial.print("myFile: ");
      //      Serial.print(myFile);
      //      Serial.print("  myFile1: ");
      //      Serial.println(myFile1);
      if (!myFile && !myFile1) {
        if (serialType == BOW) {
          Serial.println("Bow");
          actionType = BOW;
          myFile = SD.open(filename[0]);
          myFile1 = SD.open(filename[1]);
        } else if (serialType == RockIsland) {
          Serial.println("RockIsland");
          //sendAdaptor();
          actionType = RockIsland;
          myFile = SD.open(filename[2]);
          myFile1 = SD.open(filename[3]);
        }
        currPacket = 0;
        currPacket1 = 0;
      }
    }


    ////////////////////////////////////////// Parse the data
    if (myFile || myFile1) {  // TOTAL_NUM_PACKET_ROCK ends early then myFile = 0
      if (millis() - lastMillis > 50) {
        //    Serial.println("50ms");
        lastMillis = millis();
        if (actionType == BOW) {
          textParser(TOTAL_NUM_PACKET_BOW);
          textParser1(TOTAL_NUM_PACKET_BOW);
        } else if (actionType == RockIsland) {
          textParser(TOTAL_NUM_PACKET_ROCK);
          textParser1(TOTAL_NUM_PACKET_ROCK_LEFT);
        }
      }
      moveRobot();
    }
  }

  //  if(moveRobotMetro.check() == 1){
  //    moveRobot();
  //  }
}

void realeaseBrakes() {
  pwm1.setPWM(FRONT_BRAKE, 0, SERVOMIN);  // Release the brakes
  pwm1.setPWM(REAR_BRAKE, 0, SERVOMIN);
}

void pushActuator() {
  actuatorPwm = 255;
  digitalWrite(ACTUATOR_CONTROL_PIN1, HIGH);
  digitalWrite(ACTUATOR_CONTROL_PIN2, LOW);
}

void pullActuator() {
  actuatorPwm = 255;
  digitalWrite(ACTUATOR_CONTROL_PIN1, LOW);
  digitalWrite(ACTUATOR_CONTROL_PIN2, HIGH);
}

void stopActuator() {
  actuatorPwm = 0;
  digitalWrite(ACTUATOR_CONTROL_PIN1, LOW);
  digitalWrite(ACTUATOR_CONTROL_PIN2, LOW);
}

void serialEvent() {
  serialState = 1;
  char serial_byte = Serial.read();

  if (DEBUG) {
    if (Serial.available()) {
      Serial.print("serial_byte = ");
      Serial.println(serial_byte);
    }
  }

  if (serial_byte == '1') {
    gotXbeeCommand = true;
    xbee_command = COMMAND_START_JOURNEY;

  } else if (serial_byte == '2') {
    gotXbeeCommand = true;
    xbee_command = COMMAND_STOP;
  } else if (serial_byte == '3') {
    gotXbeeCommand = true;
    xbee_command = COMMAND_SING_BAWISEOM;
  }

  Serial.clear();
  while (Serial.available()) {
    Serial.read();
  }
}
