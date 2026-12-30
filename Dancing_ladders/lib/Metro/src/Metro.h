// Metro.h
// Minimal, self-contained interval-timer utility used throughout the
// Dancing_ladders firmware to schedule periodic checks (IMU polling,
// switch debouncing cadence, display refresh, xbee polling, etc.).
//
// Provides the same small API as the classic "Metro" Arduino library so the
// ported Dancing_Ladders code did not need to change:
//   Metro m = Metro(interval_ms);
//   if (m.check() == 1) { ... }   // true once every `interval_ms`
//   m.interval(new_interval_ms);  // change the interval at runtime
#pragma once

#include <Arduino.h>

class Metro {
public:
  explicit Metro(unsigned long interval_millis)
    : _interval_millis(interval_millis), _previous_millis(0) {}

  // Returns 1 if the interval has elapsed since the last time it returned 1,
  // 0 otherwise. Automatically resets on a true check (auto-reset mode).
  uint8_t check() {
    unsigned long now = millis();
    if (now - _previous_millis >= _interval_millis) {
      _previous_millis = now;
      return 1;
    }
    return 0;
  }

  // Resets the interval countdown to start from now.
  void reset() {
    _previous_millis = millis();
  }

  // Changes the interval (in milliseconds) used by check().
  void interval(unsigned long interval_millis) {
    _interval_millis = interval_millis;
  }

private:
  unsigned long _interval_millis;
  unsigned long _previous_millis;
};
