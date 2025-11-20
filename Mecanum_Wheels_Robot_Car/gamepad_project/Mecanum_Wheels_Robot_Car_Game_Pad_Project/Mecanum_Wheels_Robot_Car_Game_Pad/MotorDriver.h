// MotorDriver.h
#pragma once
#include <Arduino.h>
#include "Config.h"

class MotorDriver {
public:
  enum class Direction : uint8_t {
    Stop,
    Forward,
    Backward,
    Left,
    Right,
    RotateLeft,
    RotateRight,
    UpperLeft,
    UpperRight,
    LowerLeft,
    LowerRight,
    DriftLeft,
    DriftRight
  };

  MotorDriver(uint8_t pwm2a,
              uint8_t pwm2b,
              uint8_t pwm0a,
              uint8_t pwm0b,
              uint8_t dirEn,
              uint8_t dirLatch,
              uint8_t dirData,
              uint8_t dirClk);

  void begin();

  // Аналог твоей Motor(int Dir, ...)
  void driveRaw(uint8_t dirMask,
                uint8_t s1,
                uint8_t s2,
                uint8_t s3,
                uint8_t s4);

  // Работа через enum Direction
  void drive(Direction dir,
             uint8_t s1,
             uint8_t s2,
             uint8_t s3,
             uint8_t s4);

  void stop();

private:
  uint8_t _pwm2a;
  uint8_t _pwm2b;
  uint8_t _pwm0a;
  uint8_t _pwm0b;
  uint8_t _dirEn;
  uint8_t _dirLatch;
  uint8_t _dirData;
  uint8_t _dirClk;

  uint8_t directionToMask(Direction dir);
};
