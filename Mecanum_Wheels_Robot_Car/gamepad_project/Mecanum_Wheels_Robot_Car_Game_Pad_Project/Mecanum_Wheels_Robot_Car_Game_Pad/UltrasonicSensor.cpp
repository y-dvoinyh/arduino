// UltrasonicSensor.cpp
#include "UltrasonicSensor.h"
#include "Config.h"

UltrasonicSensor::UltrasonicSensor(uint8_t trigPin, uint8_t echoPin)
  : _trig(trigPin), _echo(echoPin) {}

void UltrasonicSensor::begin() {
  pinMode(_trig, OUTPUT);
  pinMode(_echo, INPUT);
  digitalWrite(_trig, LOW);
}

float UltrasonicSensor::distanceCm() {
  digitalWrite(_trig, LOW);
  delayMicroseconds(2);
  digitalWrite(_trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(_trig, LOW);

  unsigned long duration =
      pulseIn(_echo, HIGH, Config::ULTRASONIC_TIMEOUT_US);
  if (duration == 0) {
    return -1.0f;  // таймаут
  }

  float distance = duration / 58.0f;
  delay(10);
  return distance;
}
