# PCA9685_tmj

PCA9685の16チャンネルPWMドライバを制御するArduinoライブラリです。8/12ビット
PWM、バッファによる一括更新、チャンネルごとの位相設定、サーボ角度制御に対応
しています。

## 主な機能

- 16チャンネルの8ビット／12ビットPWM制御
- PWM値をバッファに設定し、まとめてI2C送信
- チャンネルごとの位相（タイムラグ）設定
- 度数法／ラジアンによるサーボ制御
- モータ制御・7セグメント表示用の補助ヘッダ

## 必要なもの

- I2C（`Wire`）対応のArduino互換ボード
- PCA9685モジュール
- I2Cアドレス（既定値 `0x40`。モジュールに応じて変更してください）

`PCAMotor.h`を使う場合は、別途
[MotorDriver](https://github.com/Tomoooji/MotorDriver)が必要です。

## インストール

### Arduino IDE

このリポジトリをArduinoの`libraries`ディレクトリにダウンロードまたは
クローンし、IDEを再起動してください。基本機能を使う場合は次のヘッダを
インクルードします。

```cpp
#include <PCA9685_tmj.h>
```

### PlatformIO

`platformio.ini`の`lib_deps`に追加します。

```ini
lib_deps =
    https://github.com/Tomoooji/PCA9685_tmj.git
```

## 使用例

次の例では、全16チャンネルに同じPWM値を設定して送信します。各`setPWM8bit()`
呼び出しではライブラリ内のバッファだけが更新され、`sendPWMBuffer()`で
PCA9685へ送信されます。

```cpp
#include <PCA9685_tmj.h>

PCA9685 pwm; // I2Cアドレスの既定値は0x40

void setup() {
  pwm.begin();
  pwm.setPWMFreq(1000); // PWM周波数（Hz）
}

void loop() {
  for (uint8_t channel = 0; channel < 16; ++channel) {
    pwm.setPWM8bit(channel, 128); // 8ビットデューティ：0〜255
  }
  pwm.sendPWMBuffer();
  delay(10);
}
```

## API概要

| メソッド | 説明 |
| --- | --- |
| `PCA9685(address, default_timelag)` | PCA9685を初期化します。既定のI2Cアドレスは`0x40`、位相差は`0`です。 |
| `begin(clockfreq)` | I2Cを開始してデバイスをリセットします。`clockfreq`は省略可能で、`0`の場合はI2Cクロックを変更しません。 |
| `setPWMFreq(freq)` | PWM周波数をHzで設定します。 |
| `setPWM8bit(channel, duty[, timelag])` | チャンネルの8ビットPWM値を設定します。 |
| `setPWM12bit(channel, duty[, timelag])` | チャンネルの12ビットPWM値を設定します。 |
| `setServoAngleDeg(channel, angle[, timelag])` | サーボ角度を度数法（0〜180度）で設定します。 |
| `setServoAngleRad(channel, angle[, timelag])` | サーボ角度をラジアンで設定します。 |
| `sendPWMEach(channel)` | 指定チャンネルのバッファ値を送信します。 |
| `sendPWMBuffer()` | 全16チャンネルのバッファ値を送信します。 |

チャンネル番号は`0`〜`15`です。省略可能な`timelag`はPCA9685のカウンタ値
（0〜4095）で指定します。省略した場合は、コンストラクタで指定した
`default_timelag`にチャンネル番号を掛けた値が使われます。そのため、チャンネル
0の位相差は常に0です。

`*All`メソッドの`bitmask`は8ビットで、ビット0〜7がチャンネル0〜7に対応します。
全16チャンネルを更新する場合は、各チャンネルを個別に設定してから
`sendPWMBuffer()`を呼び出してください。

## サンプル

- `example/Fade16`: 全チャンネルのPWMデューティを変化させます。
- `example/Sweep16`: 全チャンネルのサーボ角度をスイープします。
- `example/SerialDisplay`: シリアル入力値を`PCA7seg.h`で7セグメント表示します。

## 補助ヘッダ

- `PCAServo.h`: PCA9685を使った簡易サーボラッパー
- `PCAMotor.h`: 8/12ビットのモータラッパー（MotorDriverが必要）
- `PCA7seg.h`: `PCA7segInt`による7セグメント表示

## ディレクトリ構成

```text
src/
  PCA9685_tmj.h       メインAPI
  PCA9685_tmj.cpp     I2C/PWM実装
  PCAMotor.h          モータ制御用補助ヘッダ
  PCAServo.h          サーボ制御用補助ヘッダ
  PCA7seg.h           7セグメント表示用補助ヘッダ
example/
  Fade16/
  SerialDisplay/
  Sweep16/
```
---
最終更新日: 2026-12-01  
更新者: GitHub Copilot
