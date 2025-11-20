#include <Arduino.h>
#include "Config.h"
#include "MotorDriver.h"
#include "UltrasonicSensor.h"
#include "GamepadController.h"
#include "DriveController.h"

// ---------------- ГЛОБАЛЬНЫЕ ОБЪЕКТЫ ----------------

MotorDriver motors(
  Config::PWM2A,
  Config::PWM2B,
  Config::PWM0A,
  Config::PWM0B,
  Config::DIR_EN,
  Config::DIR_LATCH,
  Config::DIR_DATA,
  Config::DIR_CLK
);

UltrasonicSensor sonar(
  Config::ULTRASONIC_TRIG,
  Config::ULTRASONIC_ECHO
);

GamepadController gamepad(
  Config::PS2_DAT,
  Config::PS2_CMD,
  Config::PS2_SEL,
  Config::PS2_CLK
);

DriveController driveController(
  motors,
  sonar,
  gamepad
);

// для периодического реинита при ошибке геймпада
unsigned long lastRetryTime = 0;

// ---------------- SETUP & LOOP ----------------

void setup() {
  motors.begin();
  sonar.begin();

  // даём приёмнику/геймпаду проснуться
  delay(1000);

  gamepad.begin();     // внутри есть несколько попыток
  driveController.begin();
}

void loop() {
  // если геймпад ещё не инициализирован – периодически пробуем снова
  if (!gamepad.isConnected()) {
    unsigned long now = millis();
    if (now - lastRetryTime > 1000) {   // пробуем раз в секунду
      lastRetryTime = now;
      gamepad.reconnect();
    }
    motors.stop();
    delay(20);
    return;
  }

  // читаем состояние геймпада
  gamepad.read();

  // --- TOGGLE режимов FOLLOW / AVOID по SELECT / START ---
  if (gamepad.selectPressedOnce()) {
    driveController.toggleFollowMode();
  }

  if (gamepad.startPressedOnce()) {
    driveController.toggleAvoidMode();
  }

  // --- Движение (режимы + ручное управление) ---
  driveController.update();
}
