#pragma once
#include "PCA9685_tmj.h"

template <uint8_t NUM_7SEG_ = 9>
class PCA7segInt {
private:
  static constexpr uint16_t digit_table[11] = {
      0b00111111, // 0
      0b00000110, // 1
      0b01011011, // 2
      0b01001111, // 3
      0b01100110, // 4
      0b01101101, // 5
      0b01111101, // 6
      0b00000111, // 7
      0b01111111, // 8
      0b01101111, // 9
      0b00000000, // (blank)
  };
  static constexpr uint8_t NUM_7SEG = NUM_7SEG_;
  PCA9685 pwm;
  const uint8_t (&number_chanel)[7];        // a,b,c,d,e,f,gの順に入れる
  const uint8_t (&digit_channel)[NUM_7SEG]; // 1の位から順に入れる
  uint8_t duty;
  uint8_t num_bits[11];
public:
  PCA7segInt<NUM_7SEG>(PCA9685 &&pwm, const uint8_t (&number_chanel)[7], const uint8_t (&digit_channel)[NUM_7SEG], uint8_t duty = 255)
      : pwm(std::move(pwm)), number_chanel(number_chanel), digit_channel(digit_channel), duty(duty), value(0) {}
  PCA7segInt<NUM_7SEG>(const uint8_t (&number_chanel)[7], const uint8_t (&digit_channel)[NUM_7SEG], uint8_t duty = 255)
      : PCA7segInt<NUM_7SEG>(PCA9685(), number_chanel, digit_channel, duty) {}

  void begin() {
    this->pwm.begin();
    for (int i = 0; i < 11; i++) {
      this->num_bits[i] = this->digit_table[i] << this->number_chanel[i];
    }
  }

  void setLEDPWM(uint8_t duty) {
    this->duty = duty;
  }
  
  void write(int16_t value, bool anode_common = false) {
    int v = constrain(value, 0, pow(10, NUM_7SEG) - 1);
    for (uint8_t i = 0; i < NUM_7SEG; i++) {
      this->pwm.setPWM8bitAll(this->duty, (this->num_bits[v<0 ? 10 : v % 10] | (1 << this->digit_channel[i]) ^ (anode_common ? 0xFFFF : 0x0000)));
      this->pwm.sendPWMBuffer();
      v /= 10;
      delay(1);
    }
  }
};

template <uint8_t NUM_7SEG_ = 8>
class PCA7segFloat {};