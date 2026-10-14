#pragma once
#include "PCA9685_tmj.h"

class PCAServo {
private:
  PCA9685 &pca;
  const uint8_t &channel;
  int16_t angle;
  const int16_t min_angle;
  const int16_t max_angle;

public:
  PCAServo(PCA9685 &pca, const uint8_t &channel, const int16_t min_angle = 0,
           const int16_t max_angle = 180)
      : pca(pca), channel(channel), angle(0), min_angle(min_angle),
        max_angle(max_angle) {}
  void begin() {}
  void write() { pca.setServoAngleDeg(channel, this->angle); }
  void write(int16_t angle) {
    this->setAngle();
    this->write();
  }
  int16_t read() const { return this->angle; }
  int16_t setAngle(int16_t angle) { return this->angle = constrain(angle, min_angle, max_angle); }
};
