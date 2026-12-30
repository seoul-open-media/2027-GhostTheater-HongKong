// ════════════════════════════════════════════════════════════════════
//  Ladder.cpp — per-robot calibration table
//
//  Values below were carried over as-is from the 5 physical robots'
//  original individual sketches in Previous_code/DancingLadders:
//    ladder 1 -> Dancing_Ladders_linear_actuator_Fin_1_2 (latest revision)
//    ladder 2 -> Dancing_Ladders_linear_actuator_Fin_2_1
//    ladder 3 -> Dancing_Ladders_linear_actuator_Fin_3_1
//    ladder 4 -> Dancing_Ladders_linear_actuator_Fin_4_1
//    ladder 5 -> Dancing_Ladders_linear_actuator_Fin_5_1
// ════════════════════════════════════════════════════════════════════
#include "Ladder.h"

const LadderCalibration& ladderCalibration() {
  static const LadderCalibration calibrations[5] = {
    // leftBrakePulse, rightBrakePulse, imuThreshold1, imuThreshold4, normalSpeedPwm, slowSpeedPwm, switchDebounceIntervalMs
    /* ladder 1 */ {250, 430, 0.135f, 0.51f, 200, 120, 10},
    /* ladder 2 */ {320, 420, 0.21f,  0.56f, 150, 120, 10},
    /* ladder 3 */ {550, 480, 0.10f,  0.58f, 170, 120, 1},
    /* ladder 4 */ {450, 400, 0.10f,  0.53f, 150, 150, 10},
    /* ladder 5 */ {480, 320, 0.20f,  0.47f, 150, 120, 10},
  };
  return calibrations[LADDER_ID - 1];
}
