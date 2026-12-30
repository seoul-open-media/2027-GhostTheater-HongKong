#ifndef ROBOT_CONTROL_BOARD_DISPLAY_CONFIG_H
#define ROBOT_CONTROL_BOARD_DISPLAY_CONFIG_H

#define SCREEN_ADDRESS  0x3C
#define OLED_RESET      -1       // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_WIDTH    128     // OLED display width, in pixels
#define SCREEN_HEIGHT   64      // OLED display height, in pixels

#include "version.h"
#include <Adafruit_SSD1306.h>

// Declared here so any .cpp file that includes RCB_Display.h can use
// `display`; the single definition lives in config.cpp (compiled once).
extern Adafruit_SSD1306 display;

#endif
