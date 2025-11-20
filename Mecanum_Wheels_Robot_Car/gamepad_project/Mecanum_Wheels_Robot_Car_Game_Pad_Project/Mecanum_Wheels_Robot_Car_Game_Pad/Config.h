// Config.h
#pragma once
#include <Arduino.h>

namespace Config {

  // --- Пины геймпада PS2 ---
  constexpr uint8_t PS2_DAT = A0;  // DATA
  constexpr uint8_t PS2_CMD = A1;  // CMD
  constexpr uint8_t PS2_SEL = A4;  // ATT/SEL
  constexpr uint8_t PS2_CLK = A5;  // CLK

  // --- Пины ультразвукового датчика ---
  constexpr uint8_t ULTRASONIC_TRIG = A3;
  constexpr uint8_t ULTRASONIC_ECHO = A2;

  // --- Пины моторов ---
  constexpr uint8_t PWM2A = 11;      // M1 motor
  constexpr uint8_t PWM2B = 3;       // M2 motor
  constexpr uint8_t PWM0A = 6;       // M3 motor
  constexpr uint8_t PWM0B = 5;       // M4 motor

  constexpr uint8_t DIR_CLK   = 4;   // Data input clock line
  constexpr uint8_t DIR_EN    = 7;   // Enable
  constexpr uint8_t DIR_DATA  = 8;   // Shift register data
  constexpr uint8_t DIR_LATCH = 12;  // Output memory latch clock

  // --- Сырые коды направлений (твои старые значения) ---
  constexpr uint8_t DIR_MOVE_FORWARD     = 39;
  constexpr uint8_t DIR_MOVE_BACKWARD    = 216;
  constexpr uint8_t DIR_LEFT_MOVE        = 116;
  constexpr uint8_t DIR_RIGHT_MOVE       = 139;
  constexpr uint8_t DIR_RIGHT_ROTATE     = 149;
  constexpr uint8_t DIR_LEFT_ROTATE      = 106;
  constexpr uint8_t DIR_STOP             = 0;
  constexpr uint8_t DIR_UPPER_LEFT_MOVE  = 36;
  constexpr uint8_t DIR_UPPER_RIGHT_MOVE = 3;
  constexpr uint8_t DIR_LOWER_LEFT_MOVE  = 80;
  constexpr uint8_t DIR_LOWER_RIGHT_MOVE = 136;
  constexpr uint8_t DIR_DRIFT_LEFT       = 20;
  constexpr uint8_t DIR_DRIFT_RIGHT      = 10;

  // --- Скорости по умолчанию (Speed1..4 из исходника) ---
  constexpr uint8_t SPEED1 = 255;
  constexpr uint8_t SPEED2 = 255;
  constexpr uint8_t SPEED3 = 255;
  constexpr uint8_t SPEED4 = 255;

  // --- Параметры ультразвука ---
  constexpr unsigned long ULTRASONIC_TIMEOUT_US = 20000UL; // 20 ms

  // ---------- ПРОФИЛИ ----------

  // Профиль стиков: deadzone + диапазон скоростей
  struct StickProfile {
    int deadzoneMove;
    int deadzoneRot;
    int deadzoneDrift;
    int minSpeed;
    int maxSpeed;
  };

  // Текущий дефолт: соответствует твоему коду
  constexpr StickProfile STICK_PROFILE_DEFAULT = {
    35,  // deadzoneMove
    35,  // deadzoneRot
    35,  // deadzoneDrift
    60,  // minSpeed
    200  // maxSpeed
  };

  // Профиль для режима FOLLOW ультразвука
  struct FollowProfile {
    int tooClose;     // 0..tooClose: отъезжаем назад
    int stopMin;      // (stopMin, stopMax]: стоим
    int stopMax;
    int forwardSpeed; // скорость, если далеко
  };

  // Дефолт — 0..10 назад, 10..15 стоп, >15 вперёд со 170
  constexpr FollowProfile FOLLOW_PROFILE_DEFAULT = {
    10,  // tooClose
    10,  // stopMin
    15,  // stopMax
    170  // forwardSpeed
  };

} // namespace Config
