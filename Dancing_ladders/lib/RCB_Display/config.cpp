#include "config.h"

// Single definition of the global OLED display object declared `extern` in
// config.h. Kept in its own translation unit so RCB_Display.h can safely be
// included from multiple .cpp files (main.cpp, Display.cpp, ...) without
// causing "multiple definition of `display`" linker errors.
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, OLED_RESET);
