// ════════════════════════════════════════════════════════════════════
//  main.cpp  —  2027 Busan MOCA — Dancing_ladders
//  Teensy MicroMod (Teensy 4.0 based)
//
//  Unified firmware for all 5 "Dancing Ladders" robots. Originally each
//  robot ran its own hand-tuned copy of this sketch
//  (Previous_code/DancingLadders/Dancing_Ladders_linear_actuator_Fin_*).
//  The control logic was identical between robots; only a handful of
//  calibration numbers differed (brake servo pulse lengths, IMU
//  erect/collapse thresholds, and actuator speeds). Those are now
//  centralized in Ladder.h / Ladder.cpp as ladderCalibration(), selected at
//  build time by the LADDER_ID build flag.
//
//  To flash a specific robot, pick the matching PlatformIO environment
//  (ladder1 .. ladder5) in the VS Code status bar / PlatformIO sidebar
//  before building & uploading — see platformio.ini. No source changes are
//  needed to switch robots.
// ════════════════════════════════════════════════════════════════════

//  This file now only holds hardware/global-state instances plus setup()
//  and loop(); the per-feature logic lives in its own translation unit
//  (mirroring the original Arduino IDE .ino tabs), sharing state via
//  Globals.h:
//    IMU.cpp      — setIMU()
//    Actuator.cpp — pushActuator()/pullActuator()/stopActuator()/releaseBrakes()
//    GoLeft.cpp   — goLeft()
//    GoRight.cpp  — goRight()
//    NeoKey.cpp   — neoKey() + the 4-button debouncers
//    Xbee.cpp     — checkXbee()
//    Debug.cpp    — debug()
//    Display.cpp  — displayInit()/displaySensorData()/displayError01..03()
#include "Globals.h"

//////////////////////////////// Instances
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x7E);  // address of U4
Adafruit_NeoKey_1x4 neokey;
BMI270 imu;

//////////////////////////////// Metro (periodic-check timers)
Metro xbeeMetro = Metro(100);
Metro imuMetro = Metro(100);
Metro neoKeyMetro = Metro(100);
Metro switchMetro = Metro(10);  // actual interval set from ladderCalibration() in setup()
Metro printMetro = Metro(500);
Metro displayMetro = Metro(500);
Metro homeHoldMetro = Metro(10000);  // non-blocking replacement for the old delay(10000) in MOVE_HOME
bool homeHoldActive = false;         // true while MOVE_HOME is holding at the home position

//////////////////////////////// Debouncers (limit / position switches)
Bounce ladder_limit_switch_debounce1 = Bounce();
Bounce ladder_limit_switch_debounce2 = Bounce();
Bounce position_sense_switch_debounce = Bounce();

////////////////////////////////////////// Global state
bool ladder_limit1, ladder_limit2, position_sense;
bool left_init_flag, right_init_flag = true;
float angle = 0;
byte ladder_state, behaviour, left_state, right_state = 0;
int xbee_command, xbee_error = 0;
boolean gotXbeeCommand = false;

float imu_upper_threshold = 0;
float imu_lower_threshold = 0;

byte _speed_pwm = 0;
byte actuatorPwm = 0;  // speed of actuator 120~255

bool postion_sense_check_flag = false;
byte direction = RIGHT;

// Safety auto-stop timer (releases brakes/stops actuator after RUN_DURATION
// of uninterrupted running, in case a "stop" xbee command is missed).
unsigned long startTime = 0;
bool robotRunning = false;

////////////////////////////////////////// Setup
void setup() {
  const LadderCalibration& cal = ladderCalibration();

  pinMode(ACTUATOR_CONTROL_PIN1, OUTPUT);
  pinMode(ACTUATOR_CONTROL_PIN2, OUTPUT);

  ladder_limit_switch_debounce1.attach(LADDER_LIMIT_PIN1, INPUT_PULLUP);
  ladder_limit_switch_debounce2.attach(LADDER_LIMIT_PIN2, INPUT_PULLUP);
  position_sense_switch_debounce.attach(POSITION_SENSE_PIN, INPUT_PULLUP);

  ladder_limit_switch_debounce1.interval(5);
  ladder_limit_switch_debounce2.interval(5);
  position_sense_switch_debounce.interval(5);

  switchMetro.interval(cal.switchDebounceIntervalMs);

  imu_upper_threshold = cal.imuThreshold1;
  imu_lower_threshold = cal.imuThreshold4;
  _speed_pwm = cal.normalSpeedPwm;
  actuatorPwm = _speed_pwm;

  Serial.begin(115200);
  Serial2.begin(9600);  // Serial port for Xbee
  Wire.begin();

  // display
  Wire1.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    while (1)
      ;
  }
  delay(500);
  display.setTextColor(SSD1306_WHITE);
  display.cp437(true);
  delay(500);
  displayInit();

  uint8_t i2cAddress = BMI2_I2C_PRIM_ADDR;  // 0x68
  while (imu.beginI2C(i2cAddress) != BMI2_OK) {
    Serial.println("Error: BMI270 not connected, check wiring and I2C address!");
    displayError01();
    delay(1000);
  }
  Serial.println("BMI270 connected!");
  setIMU();

  pwm.begin();
  pwm.setPWMFreq(60);
  pwm.setPWM(LEFT_BRAKE, 0, LEFT_SERVOMIN);  // Release the brake
  pwm.setPWM(RIGHT_BRAKE, 0, LEFT_SERVOMIN);

  if (neokey.begin(0x30)) {  // begin with I2C address, default is 0x30
    Serial.println("NeoKey started!");
  } else {
    Serial.println("NeoKey Not started!");
    displayError02();
    delay(500);
    while (1)
      ;
  }

  behaviour = MOVE_STOP;
  xbee_command = WAITING;

  Serial.print("Dancing Ladders — LADDER_ID=");
  Serial.println(LADDER_ID);
  Serial.println("end of setup");
}

////////////////////////////////////////// Main loop
void loop() {
  if (neoKeyMetro.check() == 1) {
    neoKey();
  }

  if (xbeeMetro.check() == 1) {
    checkXbee();
    if (gotXbeeCommand == true) {
      const LadderCalibration& cal = ladderCalibration();

      switch (xbee_command) {
        case COMMAND_HOMEPOSITION:
          left_init_flag = true;
          left_state = STATE_LEFT_INIT;
          postion_sense_check_flag = false;
          homeHoldActive = false;
          behaviour = MOVE_HOME;
          break;

        case COMMAND_PLAY_NORMAL_SPEED:
          left_init_flag = true;
          left_state = STATE_LEFT_INIT;
          right_init_flag = true;
          right_state = STATE_RIGHT_INIT;
          postion_sense_check_flag = false;
          behaviour = MOVE;
          _speed_pwm = cal.normalSpeedPwm;
          robotRunning = true;
          startTime = millis();
          break;

        case COMMAND_STOP:
          behaviour = MOVE_STOP;
          robotRunning = false;
          break;

        case COMMAND_PLAY_SLOW_SPEED:
          left_init_flag = true;
          left_state = STATE_LEFT_INIT;
          right_init_flag = true;
          right_state = STATE_RIGHT_INIT;
          postion_sense_check_flag = false;
          behaviour = MOVE;
          _speed_pwm = cal.slowSpeedPwm;
          robotRunning = true;
          startTime = millis();
          break;

        case COMMAND_NORMAL_PROFILE:
          imu_upper_threshold = cal.imuThreshold1;
          imu_lower_threshold = cal.imuThreshold4;
          break;

        case COMMAND_LOW_PROFILE:
          imu_upper_threshold = IMU_THRESHOLD_3;
          imu_lower_threshold = cal.imuThreshold4;
          break;

        case COMMAND_HIGH_PROFILE:
          imu_upper_threshold = cal.imuThreshold1;
          imu_lower_threshold = IMU_THRESHOLD_2;
          break;

        case COMMAND_STOP_AT_SENSOR_POSITION:
          postion_sense_check_flag = true;
          break;

        case COMMAND_COLLAPSE:
          behaviour = MOVE_COLLAPSE;
          robotRunning = true;
          startTime = millis();
          break;

        case COMMAND_STAND_UP:
          behaviour = MOVE_STAND_UP;
          robotRunning = true;
          startTime = millis();
          break;

        default:
          break;
      }

      gotXbeeCommand = false;
    }
  }

  // Safety auto-stop: if a "play" command has been running uninterrupted for
  // too long (e.g. a stop command was missed), release the brakes and halt.
  if (robotRunning && (millis() - startTime >= RUN_DURATION)) {
    releaseBrakes();
    stopActuator();
    robotRunning = false;
    Serial.println("Stopped automatically after 5 minutes.");
    displayError03();
    while (1)
      ;
  }

  if (imuMetro.check() == 1) {
    imu.getSensorData();
    angle = imu.data.accelY;
    if (angle < imu_upper_threshold) {
      ladder_state = ERRECTED;
    } else if (angle >= imu_upper_threshold && angle <= imu_lower_threshold) {
      ladder_state = INBETWEEN;
    } else {
      ladder_state = COLLAPSED;
    }
  }

  if (switchMetro.check() == 1) {
    ladder_limit_switch_debounce1.update();
    ladder_limit_switch_debounce2.update();
    position_sense_switch_debounce.update();

    ladder_limit1 = ladder_limit_switch_debounce1.read();
    ladder_limit2 = ladder_limit_switch_debounce2.read();
    position_sense = position_sense_switch_debounce.read();
  }

  // Only let the auto-reversing MOVE behaviour react to the limit switches
  // here; MOVE_HOME/MOVE_STOP manage left_state/right_state themselves and
  // would otherwise get their state machine reset on every loop iteration.
  if (behaviour == MOVE) {
    if (ladder_limit1 == 0) {
      right_init_flag = true;
      right_state = STATE_RIGHT_INIT;
      direction = RIGHT;
    } else if (ladder_limit2 == 0) {
      left_init_flag = true;
      left_state = STATE_LEFT_INIT;
      direction = LEFT;
    }
  }

  switch (behaviour) {
    case MOVE:
      if (direction == LEFT) {
        goLeft();
      } else if (direction == RIGHT) {
        goRight();
      }

      if (postion_sense_check_flag == true) {
        if (position_sense == 0) {
          behaviour = MOVE_STOP;
          postion_sense_check_flag = false;
        }
      }
      break;

    case MOVE_STOP:
      releaseBrakes();
      stopActuator();
      break;

    // COMMAND_COLLAPSE: release both brakes and push the actuator until the
    // IMU reports the ladder is fully COLLAPSED, then hold there (MOVE_STOP).
    case MOVE_COLLAPSE:
      if (ladder_state == COLLAPSED) {
        releaseBrakes();
        stopActuator();
        robotRunning = false;
        behaviour = MOVE_STOP;
      } else {
        releaseBrakes();
        pushActuator();
      }
      break;

    // COMMAND_STAND_UP: release both brakes and pull the actuator until the
    // IMU reports the ladder is fully ERRECTED, then hold there (MOVE_STOP).
    case MOVE_STAND_UP:
      if (ladder_state == ERRECTED) {
        releaseBrakes();
        stopActuator();
        robotRunning = false;
        behaviour = MOVE_STOP;
      } else {
        releaseBrakes();
        pullActuator();
      }
      break;

    case MOVE_HOME:
      goLeft();
      if (ladder_limit1 == 0) {
        releaseBrakes();
        pullActuator();
        // Non-blocking hold: start the 10s timer the first time we reach the
        // home limit switch, then keep checking it on later loop iterations
        // instead of blocking with delay(10000). This keeps neoKey()/Xbee
        // Stop commands responsive during the hold.
        if (!homeHoldActive) {
          homeHoldActive = true;
          homeHoldMetro.reset();
        }
        if (homeHoldMetro.check() == 1) {
          homeHoldActive = false;
          behaviour = MOVE_STOP;
        }
      } else {
        homeHoldActive = false;
      }

      if (postion_sense_check_flag == true) {
        if (position_sense == 0) {
          behaviour = MOVE_STOP;
          postion_sense_check_flag = false;
        }
      }
      break;

    default:
      break;
  }

  analogWrite(M3_PWM_PIN, actuatorPwm);

  if (displayMetro.check() == 1) displaySensorData();
  debug();
}
