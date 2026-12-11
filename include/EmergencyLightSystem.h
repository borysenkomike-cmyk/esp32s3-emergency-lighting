#pragma once
#include <Arduino.h>

class EmergencyLightSystem {
public:
  void begin();
  void update();

private:
  bool _lastPowerState = false;

  bool _alertActive = false;
  bool _redLedState = false;
  unsigned long _alertStartMs = 0;
  unsigned long _lastBlinkMs = 0;

  void startAlert(unsigned long now);
  void updateAlert(unsigned long now);
  void updateMainLight(bool hasPower);
};