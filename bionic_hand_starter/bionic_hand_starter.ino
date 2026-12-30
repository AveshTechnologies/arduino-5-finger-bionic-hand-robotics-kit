#include <Servo.h>

// Arduino Uno R3 + Sensor Shield V5 (SEL jumper removed, external 5V 3A PSU)
// Reference pin map: Thumb=D3, Index=D5, Middle=D6, Ring=D9, Pinky=D10
// Match pin order and rest angles to your wiring PDF before attaching tendons.
const uint8_t SERVO_PINS[5] = {3, 5, 6, 9, 10};

// Calibrate open/closed angles BEFORE tying braided Dyneema tendons
const uint8_t OPEN_DEG[5]   = {15, 15, 15, 15, 15};
const uint8_t CLOSED_DEG[5] = {155, 160, 160, 160, 160};

Servo fingers[5];

void moveHand(const bool curl[5], uint16_t staggerMs = 20) {
  for (uint8_t i = 0; i < 5; i++) {
    fingers[i].write(curl[i] ? CLOSED_DEG[i] : OPEN_DEG[i]);
    delay(staggerMs); // Stagger pulses to cut peak inrush on 5V 3A rail
  }
}

void setup() {
  for (uint8_t i = 0; i < 5; i++) {
    fingers[i].attach(SERVO_PINS[i]);
    fingers[i].write(OPEN_DEG[i]);
    delay(40);
  }
}

void loop() {
  const bool openPose[5]  = {false, false, false, false, false};
  const bool fistPose[5]  = {true,  true,  true,  true,  true};
  const bool peacePose[5] = {true,  false, false, true,  true};
  const bool pinchPose[5] = {true,  true,  false, false, false};

  moveHand(openPose);  delay(1500);
  moveHand(fistPose);  delay(1500);
  moveHand(peacePose); delay(1500);
  moveHand(pinchPose); delay(1500);
}
