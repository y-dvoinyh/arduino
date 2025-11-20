// UltrasonicSensor.h
#pragma once
#include <Arduino.h>

class UltrasonicSensor {
public:
  UltrasonicSensor(uint8_t trigPin, uint8_t echoPin);

  void begin();
  float distanceCm();  // -1 если нет эха (таймаут)

private:
  uint8_t _trig;
  uint8_t _echo;
};
