#ifndef UNIT_TEST
#include <Arduino.h>
#include "EmergencyLightSystem.h"

EmergencyLightSystem emergencySystem;

void setup() {
  Serial.begin(115200);
  emergencySystem.begin();
}

void loop() {
  emergencySystem.update();
}
#endif