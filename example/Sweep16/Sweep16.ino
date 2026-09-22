/* Sweep16.ino
  Sweep all 16 channels of PCA9685 with servo angles.
*/

#include <PCA9685_tmj.h>

PCA9685 pca9685(0x40);

void setup() {
  pca9685.begin();
  pca9685.setPWMFreq(SERVO_DEFAULT_PWM_FREQ);
}

void loop() {
  // Example usage: Sweep all 16 channels
  int angle = makeAngleSweep();
  for (int i = 0; i < 16; i++) {
    pca9685.setServoAngleDeg(i, angle);
  }
  pca9685.sendPWMBuffer();
  delay(15);
}

int makeAngleSweep() {
  static int angle = 0;
  static int increment = 1;

  angle += increment;
  if (angle >= SERVO_MAX_ANGLE || angle <= SERVO_MIN_ANGLE) {
    increment = -increment; // Reverse direction
  }
  return angle;
}