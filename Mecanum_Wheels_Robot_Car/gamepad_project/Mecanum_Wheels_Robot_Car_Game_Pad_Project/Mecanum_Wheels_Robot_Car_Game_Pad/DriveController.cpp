// DriveController.cpp
#include "DriveController.h"

DriveController::DriveController(MotorDriver& motors,
                                 UltrasonicSensor& sonar,
                                 GamepadController& pad)
  : _motors(motors),
    _sonar(sonar),
    _pad(pad),
    _stickProfile(Config::STICK_PROFILE_DEFAULT),
    _followProfile(Config::FOLLOW_PROFILE_DEFAULT),
    _followMode(false),
    _avoidMode(false),
    _flag(true)
{}

void DriveController::begin() {
  // пока ничего не нужно
}

void DriveController::setStickProfile(const Config::StickProfile& profile) {
  _stickProfile = profile;
}

void DriveController::setFollowProfile(const Config::FollowProfile& profile) {
  _followProfile = profile;
}

void DriveController::toggleFollowMode() {
  if (_followMode) {
    _followMode = false;
  } else {
    _followMode = true;
    _avoidMode  = false;
  }
  _motors.stop();
}

void DriveController::toggleAvoidMode() {
  if (_avoidMode) {
    _avoidMode = false;
  } else {
    _avoidMode  = true;
    _followMode = false;
  }
  _motors.stop();
}

int DriveController::stickToSpeed(int value, int deadzone) const {
  if (value < deadzone) return 0;
  if (value > 127) value = 127;

  long s = map(value,
               deadzone, 127,
               _stickProfile.minSpeed,
               _stickProfile.maxSpeed);
  if (s < 0)   s = 0;
  if (s > 255) s = 255;
  return (int)s;
}

void DriveController::handleAvoidMode() {
  using Dir = MotorDriver::Direction;

  int Front_Distance = (int)_sonar.distanceCm();

  if (0 < Front_Distance && Front_Distance <= 45) {
    if (Front_Distance <= 20) {
      _flag = !_flag;
      _motors.stop();
      delay(250);

      _motors.drive(Dir::Backward,
                    Config::SPEED1, Config::SPEED2,
                    Config::SPEED3, Config::SPEED4);
      delay(200);

      _motors.stop();
      delay(250);

      if (_flag) {
        _motors.drive(Dir::RotateLeft,
                      Config::SPEED1, Config::SPEED2,
                      Config::SPEED3, Config::SPEED4);
      } else {
        _motors.drive(Dir::RotateRight,
                      Config::SPEED1, Config::SPEED2,
                      Config::SPEED3, Config::SPEED4);
      }
      delay(100);
      _motors.stop();
      delay(250);

    } else {
      _motors.stop();
      delay(250);

      if (_flag) {
        _motors.drive(Dir::RotateLeft,
                      Config::SPEED1, Config::SPEED2,
                      Config::SPEED3, Config::SPEED4);
      } else {
        _motors.drive(Dir::RotateRight,
                      Config::SPEED1, Config::SPEED2,
                      Config::SPEED3, Config::SPEED4);
      }
      delay(100);
      _motors.stop();
      delay(250);
    }

  } else {
    _motors.drive(Dir::Forward,
                  100, 100, 100, 100);
  }
}

void DriveController::handleFollowMode() {
  using Dir = MotorDriver::Direction;

  int Front_Distance = (int)_sonar.distanceCm();

  if (Front_Distance >= 0 &&
      Front_Distance <= _followProfile.tooClose)
  {
    _motors.drive(Dir::Backward,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
    delay(20);
  }
  else if (Front_Distance > _followProfile.stopMin &&
           Front_Distance <= _followProfile.stopMax)
  {
    _motors.stop();
    delay(20);
  }
  else {
    _motors.drive(Dir::Forward,
                  _followProfile.forwardSpeed,
                  _followProfile.forwardSpeed,
                  _followProfile.forwardSpeed,
                  _followProfile.forwardSpeed);
    delay(20);
  }
}

void DriveController::handleManualMode() {
  using Dir = MotorDriver::Direction;

  // ===== СТИКИ: плавное управление =====

  int lx = (int)_pad.analog(PSS_LX) - 128;   // -127..+127
  int ly = 128 - (int)_pad.analog(PSS_LY);   // вверх +, вниз -
  int rx = (int)_pad.analog(PSS_RX) - 128;   // поворот: вправо +, влево -
  int ry = 128 - (int)_pad.analog(PSS_RY);   // правый стик: вверх +, вниз -

  const int DEADZONE_MOVE  = _stickProfile.deadzoneMove;
  const int DEADZONE_ROT   = _stickProfile.deadzoneRot;
  const int DEADZONE_DRIFT = _stickProfile.deadzoneDrift;

  int adx = abs(lx);
  int ady = abs(ly);
  int arx = abs(rx);
  int ary = abs(ry);

  // 1) Правый стик по X — поворот
  if (arx > DEADZONE_ROT) {
    int sp = stickToSpeed(arx, DEADZONE_ROT);
    if (rx > 0) {
      _motors.drive(Dir::RotateRight, sp, sp, sp, sp);
    } else {
      _motors.drive(Dir::RotateLeft,  sp, sp, sp, sp);
    }
    delay(20);
    return;
  }

  // 2) Правый стик по Y — дрифт передними колесами
  if (ary > DEADZONE_DRIFT) {
    int spF = stickToSpeed(ary, DEADZONE_DRIFT);
    if (ry > 0) {
      // стик вверх — дрифт влево (только передние)
      _motors.drive(Dir::DriftLeft, spF, spF, 0, 0);
    } else {
      // стик вниз — дрифт вправо (только передние)
      _motors.drive(Dir::DriftRight, spF, spF, 0, 0);
    }
    delay(20);
    return;
  }

  // 3) Левый стик — движение
  if (adx > DEADZONE_MOVE || ady > DEADZONE_MOVE) {
    int mag = (adx > ady) ? adx : ady;
    int sp  = stickToSpeed(mag, DEADZONE_MOVE);

    Dir dir;

    // почти вперёд/назад
    if (ady >= adx * 13 / 10) {
      if (ly > 0) {
        dir = Dir::Forward;
      } else {
        dir = Dir::Backward;
      }
    }
    // почти влево/вправо
    else if (adx >= ady * 13 / 10) {
      if (lx > 0) {
        dir = Dir::Right;
      } else {
        dir = Dir::Left;
      }
    }
    // диагонали
    else {
      if (ly > 0 && lx < 0)      dir = Dir::UpperLeft;
      else if (ly > 0 && lx > 0) dir = Dir::UpperRight;
      else if (ly < 0 && lx < 0) dir = Dir::LowerLeft;
      else                       dir = Dir::LowerRight;
    }

    _motors.drive(dir, sp, sp, sp, sp);
    delay(20);
    return;
  }

  // ===== Если стики в центре — работаем по КНОПКАМ (как раньше) =====

  // Диагонали:
  if (_pad.button(PSB_TRIANGLE)) {
    _motors.drive(Dir::UpperLeft,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_CIRCLE)) {
    _motors.drive(Dir::UpperRight,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_SQUARE)) {
    _motors.drive(Dir::LowerLeft,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_CROSS)) {
    _motors.drive(Dir::LowerRight,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }

  // Повороты:
  else if (_pad.button(PSB_L1)) {
    _motors.drive(Dir::RotateLeft,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_R1)) {
    _motors.drive(Dir::RotateRight,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }

  // Дрифт:
  else if (_pad.button(PSB_L2)) {
    _motors.drive(Dir::DriftLeft,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_R2)) {
    _motors.drive(Dir::DriftRight,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }

  // D-pad:
  else if (_pad.button(PSB_PAD_UP)) {
    _motors.drive(Dir::Forward,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_PAD_DOWN)) {
    _motors.drive(Dir::Backward,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_PAD_LEFT)) {
    _motors.drive(Dir::Left,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else if (_pad.button(PSB_PAD_RIGHT)) {
    _motors.drive(Dir::Right,
                  Config::SPEED1, Config::SPEED2,
                  Config::SPEED3, Config::SPEED4);
  }
  else {
    _motors.stop();
  }

  delay(20);
}

void DriveController::update() {
  // под управлением SELECT/START (в loop)
  if (_followMode) {
    handleFollowMode();
    return;
  }
  if (_avoidMode) {
    handleAvoidMode();
    return;
  }

  // иначе ручной режим
  handleManualMode();
}
