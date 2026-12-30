// ════════════════════════════════════════════════════════════════════
//  Debug.cpp — serial debug print (only active when DEBUG is set in
//  Ladder.h)
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void debug() {
  if (DEBUG) {
    if (printMetro.check() == 1) {
      Serial.print("Y: ");
      Serial.print(imu.data.accelY, 4);
      Serial.print("\t");
      Serial.print("ladder_limit1: ");
      Serial.print(ladder_limit1);
      Serial.print("\t");
      Serial.print("ladder_limit2: ");
      Serial.print(ladder_limit2);
      Serial.print("\t");
      Serial.print("postion_sense: ");
      Serial.println(position_sense);
    }
  }
}
