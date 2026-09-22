/* SerialDisplay.ino 
  Display numbers on the serial monitor with 7-segment display style.
*/
#include <PCA7seg.h>

constexpr uint8_t number_chanel[7] = {0, 1, 2, 3, 4, 5, 6}; // a,b,c,d,e,f,gの順に入れる
constexpr uint8_t digit_channel[9] = {7, 8, 9, 10, 11, 12, 13, 14, 15}; // 1の位から順に入れる
constexpr uint8_t LED_PWM = 255;

PCA7segInt<9> pca7seg(number_chanel, digit_channel, LED_PWM);

void setup() {
  Serial.begin(115200);
  pca7seg.begin();
}

void loop() {
  int16_t value = Serial.readStringUntil('\n').toInt();
  pca7seg.write(value);
}