/* Fade16.ino
  Fade all 16 channels of PCA9685 with 8-bit PWM.
*/
#include <PCA9685_tmj.h>

PCA9685 pca9685;

void setup() {
  Serial.begin(9600);
  pca9685.begin();
  pca9685.setPWMFreq(1000);
}

void loop() {
  // Example usage: Fade all 16 channels
  int duty = makeDutySweep();
  for (int i = 0; i < 16; i++) {
    pca9685.setPWM8bit(i, duty);
  }
  pca9685.sendPWMBuffer();
  delay(10);
  Serial.println(duty);
}

int makeDutySweep() {
  static int duty = 0;
  static int increment = 1;

  duty += increment;
  if (duty >= 255 || duty <= 0) {
    increment = -increment; // Reverse direction
  }
  return duty;
}