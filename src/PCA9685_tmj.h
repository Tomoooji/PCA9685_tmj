#ifndef _PCA9685_H
#define _PCA9685_H

#if ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

#if defined(ARDUINO_ARCH_ESP32)
// ESP32系列
constexpr size_t I2C_BUFFER_SIZE = 128;
#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_RP2040)
// SAMD系列(Zero/MKR), RP2040(Pico)系列(らしい)
constexpr size_t I2C_BUFFER_SIZE = 256;
#else
// その他のアーキテクチャ
constexpr size_t I2C_BUFFER_SIZE = 32;
#endif

constexpr uint16_t PCA9685_SUBADR1 = 0x2;
constexpr uint16_t PCA9685_SUBADR2 = 0x3;
constexpr uint16_t PCA9685_SUBADR3 = 0x4;
constexpr uint16_t PCA9685_MODE1 = 0x0;
constexpr uint16_t PCA9685_PRESCALE = 0xFE;
constexpr uint16_t LED0_ON_L = 0x6;
constexpr uint16_t LED0_ON_H = 0x7;
constexpr uint16_t LED0_OFF_L = 0x8;
constexpr uint16_t LED0_OFF_H = 0x9;
constexpr uint16_t ALLLED_ON_L = 0xFA;
constexpr uint16_t ALLLED_ON_H = 0xFB;
constexpr uint16_t ALLLED_OFF_L = 0xFC;
constexpr uint16_t ALLLED_OFF_H = 0xFD;

constexpr uint8_t SERVO_DEFAULT_PWM_FREQ = 50; // サーボのPWM周波数 (Hz)
constexpr uint8_t SERVO_MIN_ANGLE = 0;         // サーボの最小角度
constexpr uint8_t SERVO_MAX_ANGLE = 180;       // サーボの最大角度
constexpr uint16_t SERVO_MIN_PULSE = 102;      // サーボの最小パルス幅(12bit * 0.5ms / 20ms = 102)
constexpr uint16_t SERVO_MAX_PULSE = 512;      // サーボの最大パルス幅(12bit * 2.5ms / 20ms = 512)

class PCA9685 {
private:
  uint8_t i2c_addr;
  uint8_t read8(uint8_t addr);
  void write8(uint8_t addr, uint8_t d);

protected:
  uint16_t buffer[32];
  const uint16_t default_timelag;

public:
  PCA9685(uint8_t addr = 0x40, uint16_t default_timelag = 0);
  void begin(uint32_t clockfreq = 0);
  void reset(void);
  void setPWMFreq(float freq);
  void setPWM8bit(uint8_t channel, uint8_t duty);
  void setPWM8bit(uint8_t channel, uint8_t duty, uint16_t timelag);
  void setPWM8bitAll(uint8_t duty, uint8_t bitmask = 0xFF);
  void setPWM12bit(uint8_t channel, uint16_t duty);
  void setPWM12bit(uint8_t channel, uint16_t duty, uint16_t timelag);
  void setPWM12bitAll(uint16_t duty, uint8_t bitmask = 0xFF);
  void setServoAngleDeg(uint8_t channel, int degrees);
  void setServoAngleDeg(uint8_t channel, int degrees, uint16_t timelag);
  void setServoAngleDegAll(int degrees, uint8_t bitmask = 0xFF);
  void setServoAngleRad(uint8_t channel, float radians);
  void setServoAngleRad(uint8_t channel, float radians, uint16_t timelag);
  void setServoAngleRadAll(float radians, uint8_t bitmask = 0xFF);
  void sendPWMEach(uint8_t channel);
  void sendPWMBuffer();
};

#endif