#pragma once

#include "PCA9685_tmj.h"
#include <AnalogMotorDriver.h>
// from https://github.com/Tomoooji/MotorDriver/commit/3d8e54ece02f4aee218c87eac43b0cbd1a1dc239
//   or https://github.com/Tomoooji/MotorDriver/tree/dev-rewrite

class PCAMotor8bit : public AnalogMotor_Base<255, 2> {
private:
  PCA9685 &_pwm;

public:
  // しょうがないのでchannelsのつもりでpinsを使う
  PCAMotor8bit(PCA9685 &pwm, const uint8_t (&channels)[2]) : _pwm(pwm), AnalogMotor_Base<255, 2>(channels) {}
  using AnalogMotor_Base<255, 2>::write;
  void begin() override {}
  int write() override {
    this->_pwm.setPWM8bit(this->_pins[0], max(this->_speed, 0));
    this->_pwm.setPWM8bit(this->_pins[1], max(-this->_speed, 0));
    return this->_speed;
  }
};

class PCAMotor12bit : public AnalogMotor_Base<4095, 2> {
private:
  PCA9685 &_pwm;

public:
  // しょうがないのでchannelsのつもりでpinsを使う
  PCAMotor12bit(PCA9685 &pwm, const uint8_t (&channels)[2]) : _pwm(pwm), AnalogMotor_Base<4095, 2>(channels) {}
  using AnalogMotor_Base<4095, 2>::write;
  void begin() override {}
  int write() override {
    this->_pwm.setPWM12bit(this->_pins[0], max(this->_speed, 0));
    this->_pwm.setPWM12bit(this->_pins[1], max(-this->_speed, 0));
    return this->_speed;
  }
};

using PCAMotor = PCAMotor8bit;