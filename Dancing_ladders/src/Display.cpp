// ════════════════════════════════════════════════════════════════════
//  Display.cpp — OLED (SSD1306) status screens
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void displayInit() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);

  display.print("Dancing Ladders v.");
  display.println(VERSION);
  display.println();
  display.print("Ladder ID: ");
  display.println(LADDER_ID);
  display.print("Software v.");
  display.println(SOFT_VERSION);
  display.println();
  display.display();
}

void displaySensorData() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);

  display.print("Xbee Command(e");
  display.print(xbee_error);
  display.println(")");
  switch (xbee_command) {
    case COMMAND_HOMEPOSITION:
      display.println("HOMEPOSITION");
      break;
    case COMMAND_PLAY_NORMAL_SPEED:
      display.println("PLAY_NORMAL_SPEED");
      break;
    case COMMAND_STOP:
      display.println("STOP");
      break;
    case COMMAND_PLAY_SLOW_SPEED:
      display.println("PLAY_SLOW_SPEED");
      break;
    case COMMAND_NORMAL_PROFILE:
      display.println("NORMAL_PROFILE");
      break;
    case COMMAND_LOW_PROFILE:
      display.println("LOW_PROFILE");
      break;
    case COMMAND_HIGH_PROFILE:
      display.println("HIGH_PROFILE");
      break;
    case COMMAND_STOP_AT_SENSOR_POSITION:
      display.println("STOP_AT_SENSOR_POSITION");
      break;
    case COMMAND_COLLAPSE:
      display.println("COLLAPSE");
      break;
    case COMMAND_STAND_UP:
      display.println("STAND_UP");
      break;
    case WAITING:
      display.println("Waiting...");
      break;
    default:
      break;
  }

  display.print("State: ");
  switch (ladder_state) {
    case ERRECTED:
      display.println("ERRECTED");
      break;
    case COLLAPSED:
      display.println("COLLAPSED");
      break;
    case INBETWEEN:
      display.println("INBETWEEN");
      break;
    default:
      break;
  }

  display.print("Angle: ");
  display.println(angle);

  display.print("limit1: ");
  display.print(ladder_limit1);

  display.print(" limit2: ");
  display.println(ladder_limit2);

  display.print("postion: ");
  display.print(position_sense);
  display.display();
}

void displayError01() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("BMI270 not detected");
  display.display();
}

void displayError02() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("Neokey not detected");
  display.display();
}

void displayError03() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("Stopped automatically after 5 minutes.");
  display.println("Restart Me Please!");
  display.display();
}
