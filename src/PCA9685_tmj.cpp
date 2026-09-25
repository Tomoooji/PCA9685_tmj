#include "PCA9685_tmj.h"
#include <Wire.h>

#if defined(ARDUINO_SAM_DUE)
#define WIRE Wire1
#else
#define WIRE Wire
#endif

PCA9685::PCA9685(uint8_t addr, uint16_t default_timelag) : i2c_addr(addr), default_timelag(default_timelag) {}

void PCA9685::begin(uint32_t clockfreq) {
  WIRE.begin();
  if (clockfreq) WIRE.setClock(clockfreq);
  reset();
}

void PCA9685::reset(void) { write8(PCA9685_MODE1, 0x0); }

void PCA9685::setPWMFreq(float freq) {
  float prescaleval = 25000000;
  prescaleval /= 4096;
  prescaleval /= freq;
  prescaleval -= 1;
  uint8_t prescale = floor(prescaleval + 0.5);

  uint8_t oldreg = read8(PCA9685_MODE1);
  uint8_t newreg = (oldreg & 0x7F) | 0x10; // sleep
  write8(PCA9685_MODE1, newreg);           // go to sleep
  write8(PCA9685_PRESCALE, prescale);      // set the prescaler
  write8(PCA9685_MODE1, oldreg);
  delay(5);
  write8(PCA9685_MODE1,
         oldreg |
             0xa1); //  This sets the MODE1 register to turn on auto increment.
}

void PCA9685::setPWM8bit(uint8_t channel, uint8_t duty) {
  this->setPWM8bit(channel, duty, this->default_timelag * channel);
}

void PCA9685::setPWM8bit(uint8_t channel, uint8_t duty, uint16_t timelag) {
  // ほぼ線形な8bit→12bit変換(らしい)
  this->setPWM12bit(channel, (uint16_t)(duty << 4) | (duty >> 4), timelag);
}

void PCA9685::setPWM8bitAll(uint8_t duty, uint8_t bitmask) {
  for (uint8_t channel = 0; channel < 16; channel++) {
    if (bitmask & (1 << channel)) {
      this->setPWM8bit(channel, duty);
    }
  }
}

void PCA9685::setPWM12bit(uint8_t channel, uint16_t duty) {
  this->setPWM12bit(channel, duty, this->default_timelag * channel);
}

void PCA9685::setPWM12bit(uint8_t channel, uint16_t duty, uint16_t timelag) {
  this->buffer[channel * 2] = timelag;
  this->buffer[channel * 2 + 1] = (timelag + duty) & 0x0FFF; // 4096に対する剰余
}

void PCA9685::setPWM12bitAll(uint16_t duty, uint8_t bitmask) {
  for (uint8_t channel = 0; channel < 16; channel++) {
    if (bitmask & (1 << channel)) {
      this->setPWM12bit(channel, duty);
    }
  }
}

void PCA9685::setServoAngleDeg(uint8_t channel, int degAngle) {
  this->setServoAngleDeg(channel, degAngle, this->default_timelag * channel);
}

void PCA9685::setServoAngleDeg(uint8_t channel, int degAngle, uint16_t timelag) {
  uint16_t pulse = map(constrain(degAngle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE),
                       SERVO_MIN_ANGLE, SERVO_MAX_ANGLE, SERVO_MIN_PULSE, SERVO_MAX_PULSE);
  this->setPWM12bit(channel, pulse, timelag);
}

void PCA9685::setServoAngleDegAll(int degAngle, uint8_t bitmask) {
  for (uint8_t channel = 0; channel < 16; channel++) {
    if (bitmask & (1 << channel)) {
      this->setServoAngleDeg(channel, degAngle);
    }
  }
}

void PCA9685::setServoAngleRad(uint8_t channel, float radAngle) {
  this->setServoAngleRad(channel, radAngle, this->default_timelag * channel);
}

void PCA9685::setServoAngleRad(uint8_t channel, float radAngle, uint16_t timelag) {
  this->setServoAngleDeg(channel, degrees(radAngle), timelag);
}

void PCA9685::setServoAngleRadAll(float radAngle, uint8_t bitmask) {
  for (uint8_t channel = 0; channel < 16; channel++) {
    if (bitmask & (1 << channel)) {
      this->setServoAngleRad(channel, radAngle);
    }
  }
}

void PCA9685::sendPWMEach(uint8_t channel) {
  WIRE.beginTransmission(i2c_addr);
  WIRE.write(LED0_ON_L + 4 * channel);
  WIRE.write(this->buffer[channel * 2]);
  WIRE.write(this->buffer[channel * 2] >> 8);
  WIRE.write(this->buffer[channel * 2 + 1]);
  WIRE.write(this->buffer[channel * 2 + 1] >> 8);
  WIRE.endTransmission();
}

void PCA9685::sendPWMBuffer() {
  size_t SEND_DATA_SIZE = 1;
  WIRE.beginTransmission(i2c_addr);
  for (uint8_t channel = 0; channel < 16; channel++) {
    SEND_DATA_SIZE += 4;
    if (SEND_DATA_SIZE >= I2C_BUFFER_SIZE) {
      WIRE.endTransmission();
      SEND_DATA_SIZE = 1;
      WIRE.beginTransmission(i2c_addr);
    }
    WIRE.write(LED0_ON_L + 4 * channel);
    WIRE.write(this->buffer[channel * 2]);
    WIRE.write(this->buffer[channel * 2] >> 8);
    WIRE.write(this->buffer[channel * 2 + 1]);
    WIRE.write(this->buffer[channel * 2 + 1] >> 8);
  }
  WIRE.endTransmission();
}

void PCA9685::write8(uint8_t addr, uint8_t d) {
  WIRE.beginTransmission(i2c_addr);
  WIRE.write(addr);
  WIRE.write(d);
  WIRE.endTransmission();
}

uint8_t PCA9685::read8(uint8_t addr) {
  WIRE.beginTransmission(i2c_addr);
  WIRE.write(addr);
  WIRE.endTransmission();

  WIRE.requestFrom((uint8_t)i2c_addr, (uint8_t)1);
  return WIRE.read();
}