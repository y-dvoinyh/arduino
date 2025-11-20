// MotorDriver.cpp
#include "MotorDriver.h"

MotorDriver::MotorDriver(uint8_t pwm2a,
                         uint8_t pwm2b,
                         uint8_t pwm0a,
                         uint8_t pwm0b,
                         uint8_t dirEn,
                         uint8_t dirLatch,
                         uint8_t dirData,
                         uint8_t dirClk)
  : _pwm2a(pwm2a),
    _pwm2b(pwm2b),
    _pwm0a(pwm0a),
    _pwm0b(pwm0b),
    _dirEn(dirEn),
    _dirLatch(dirLatch),
    _dirData(dirData),
    _dirClk(dirClk) {}

void MotorDriver::begin() {
  pinMode(_pwm2a, OUTPUT);
  pinMode(_pwm2b, OUTPUT);
  pinMode(_pwm0a, OUTPUT);
  pinMode(_pwm0b, OUTPUT);

  pinMode(_dirClk,   OUTPUT);
  pinMode(_dirEn,    OUTPUT);
  pinMode(_dirData,  OUTPUT);
  pinMode(_dirLatch, OUTPUT);

  // как в оригинале — EN = LOW (включаем драйвер)
  digitalWrite(_dirEn, LOW);

  stop();
}

void MotorDriver::driveRaw(uint8_t dirMask,
                           uint8_t s1,
                           uint8_t s2,
                           uint8_t s3,
                           uint8_t s4)
{
  analogWrite(_pwm2a, s1);
  analogWrite(_pwm2b, s2);
  analogWrite(_pwm0a, s3);
  analogWrite(_pwm0b, s4);

  digitalWrite(_dirLatch, LOW);
  shiftOut(_dirData, _dirClk, MSBFIRST, dirMask);
  digitalWrite(_dirLatch, HIGH);
}

uint8_t MotorDriver::directionToMask(Direction dir) {
  using D = Direction;
  switch (dir) {
    case D::Stop:         return Config::DIR_STOP;
    case D::Forward:      return Config::DIR_MOVE_FORWARD;
    case D::Backward:     return Config::DIR_MOVE_BACKWARD;
    case D::Left:         return Config::DIR_LEFT_MOVE;
    case D::Right:        return Config::DIR_RIGHT_MOVE;
    case D::RotateLeft:   return Config::DIR_LEFT_ROTATE;
    case D::RotateRight:  return Config::DIR_RIGHT_ROTATE;
    case D::UpperLeft:    return Config::DIR_UPPER_LEFT_MOVE;
    case D::UpperRight:   return Config::DIR_UPPER_RIGHT_MOVE;
    case D::LowerLeft:    return Config::DIR_LOWER_LEFT_MOVE;
    case D::LowerRight:   return Config::DIR_LOWER_RIGHT_MOVE;
    case D::DriftLeft:    return Config::DIR_DRIFT_LEFT;
    case D::DriftRight:   return Config::DIR_DRIFT_RIGHT;
    default:              return Config::DIR_STOP;
  }
}

void MotorDriver::drive(Direction dir,
                        uint8_t s1,
                        uint8_t s2,
                        uint8_t s3,
                        uint8_t s4)
{
  uint8_t mask = directionToMask(dir);
  driveRaw(mask, s1, s2, s3, s4);
}

void MotorDriver::stop() {
  drive(Direction::Stop, 0, 0, 0, 0);
}
