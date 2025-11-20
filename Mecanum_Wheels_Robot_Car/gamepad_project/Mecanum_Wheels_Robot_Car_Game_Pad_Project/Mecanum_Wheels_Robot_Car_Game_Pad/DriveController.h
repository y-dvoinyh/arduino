// DriveController.h
#pragma once
#include <Arduino.h>
#include "MotorDriver.h"
#include "UltrasonicSensor.h"
#include "GamepadController.h"
#include "Config.h"

class DriveController {
public:
  DriveController(MotorDriver& motors,
                  UltrasonicSensor& sonar,
                  GamepadController& pad);

  void begin();   // пока пусто, но на будущее
  void update();  // вызывать каждый loop (после gamepad.read())

  // управление режимами (вызываем из loop по SELECT/START)
  void toggleFollowMode();
  void toggleAvoidMode();

  bool isFollowMode() const { return _followMode; }
  bool isAvoidMode()  const { return _avoidMode;  }

  // смена профилей "на лету", если захочешь
  void setStickProfile(const Config::StickProfile& profile);
  void setFollowProfile(const Config::FollowProfile& profile);

private:
  MotorDriver&       _motors;
  UltrasonicSensor&  _sonar;
  GamepadController& _pad;

  Config::StickProfile  _stickProfile;
  Config::FollowProfile _followProfile;

  bool _followMode;
  bool _avoidMode;
  bool _flag;  // твой Flag для обхода препятствий

  void handleManualMode();
  void handleFollowMode();
  void handleAvoidMode();

  int stickToSpeed(int value, int deadzone) const;
};
