// GamepadController.h
#pragma once
#include <Arduino.h>
#include <PS2X_lib.h>

class GamepadController {
public:
  GamepadController(uint8_t dat,
                    uint8_t cmd,
                    uint8_t sel,
                    uint8_t clk);

  bool begin();      // первичная инициализация
  bool reconnect();  // повторная инициализация

  bool isConnected() const { return _errorCode == 0; }
  int  errorCode()  const { return _errorCode; }

  // вызывать каждый loop при isConnected()
  void read();

  // "как раньше"
  bool    button(uint16_t btn) const;
  uint8_t analog(uint8_t axis) const;

  // фронты нажатий SELECT / START
  bool selectPressedOnce() const;
  bool startPressedOnce()  const;

private:
  PS2X   _ps2;
  uint8_t _dat;
  uint8_t _cmd;
  uint8_t _sel;
  uint8_t _clk;

  int  _errorCode = -1;
  bool _prevSelect = false;
  bool _prevStart  = false;
  bool _curSelect  = false;
  bool _curStart   = false;

  bool configInternal();
};
