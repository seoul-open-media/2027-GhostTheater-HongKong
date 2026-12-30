// ════════════════════════════════════════════════════════════════════
//  MoveRobot.cpp — decode the current packet and drive the hardware
//
//  Packet layout (incomingPacket[], 39 bytes; 16-bit values = hi * 255 + lo):
//    [0]      255 start marker (packet ignored otherwise)
//    [1]      mode (only mode 0 drives the hardware)
//    [2]      robot id (unused)
//    [3..4]   frame time t (ms per packet, used for servo speed)
//    [5]      actuator 1 command   [6] actuator 2 command
//    [7..8]   stepper target position
//    [9..38]  servo/light targets for channels 0..14
//
//  moveRobot() runs every loop() while a sequence is active.
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

static int packetValue(int index) {
  return incomingPacket[index] * 255 + incomingPacket[index + 1];
}

static void decodePacket() {
  if (incomingPacket[0] != PACKET_START_MARK) {
    return;
  }

  mode = incomingPacket[1];
  frame_time = packetValue(3);
  a1 = incomingPacket[5];
  a2 = incomingPacket[6];
  stepper_target = packetValue(7);

  for (int i = 0; i < NUM_CHANNELS; i++) {
    servo_destination[i] = packetValue(9 + 2 * i);
  }

  updateServoIntervals();
}

void moveRobot() {
  decodePacket();

  if (mode != 0) {
    return;
  }

  moveActuators();
  moveStepper();
  moveServos();
}
