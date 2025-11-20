// GamepadController.cpp
#include "GamepadController.h"

GamepadController::GamepadController(uint8_t dat,
                                     uint8_t cmd,
                                     uint8_t sel,
                                     uint8_t clk)
  : _dat(dat), _cmd(cmd), _sel(sel), _clk(clk) {}

bool GamepadController::configInternal() {
  // параметры как в твоём скетче: pressures=false, rumble=false
  _errorCode = _ps2.config_gamepad(_clk, _cmd, _sel, _dat,
                                   false, false);
  if (_errorCode == 0) {
    // читаем состояние, чтобы не словить ложные фронты
    _ps2.read_gamepad(false, 0);
    _curSelect = _ps2.Button(PSB_SELECT);
    _curStart  = _ps2.Button(PSB_START);
    _prevSelect = _curSelect;
    _prevStart  = _curStart;
  }
  return (_errorCode == 0);
}

bool GamepadController::begin() {
  // несколько попыток (как у тебя в setup)
  for (int i = 0; i < 5; i++) {
    if (configInternal()) {
      return true;
    }
    delay(300);
  }
  return false;
}

bool GamepadController::reconnect() {
  return configInternal();
}

void GamepadController::read() {
  if (!isConnected()) return;

  _ps2.read_gamepad(false, 0);

  _prevSelect = _curSelect;
  _prevStart  = _curStart;
  _curSelect  = _ps2.Button(PSB_SELECT);
  _curStart   = _ps2.Button(PSB_START);
}

bool GamepadController::button(uint16_t btn) const {
  if (!isConnected()) return false;
  return _ps2.Button(btn);
}

uint8_t GamepadController::analog(uint8_t axis) const {
  if (!isConnected()) return 128;
  return _ps2.Analog(axis);
}

bool GamepadController::selectPressedOnce() const {
  return isConnected() && _curSelect && !_prevSelect;
}

bool GamepadController::startPressedOnce() const {
  return isConnected() && _curStart && !_prevStart;
}
