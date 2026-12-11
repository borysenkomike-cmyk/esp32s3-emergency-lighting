#include "EmergencyLightSystem.h"
#include "config.h"

void EmergencyLightSystem::begin() {
  pinMode(Config::PIN_POWER_SENSE, INPUT_PULLDOWN);
  pinMode(Config::PIN_RED_LED, OUTPUT);
  pinMode(Config::PIN_MAIN_LIGHT, OUTPUT);

  digitalWrite(Config::PIN_RED_LED, LOW);
  digitalWrite(Config::PIN_MAIN_LIGHT, LOW);

  // Фіксуємо початковий стан живлення, щоб не викликати хибну тривогу при старті
  _lastPowerState = (digitalRead(Config::PIN_POWER_SENSE) == HIGH);
}

void EmergencyLightSystem::update() {
  unsigned long now = millis();
  bool hasPower = (digitalRead(Config::PIN_POWER_SENSE) == HIGH);

  // Відстежуємо перехід HIGH -> LOW
  if (_lastPowerState && !hasPower) {
    startAlert(now);
  }
  _lastPowerState = hasPower;

  updateAlert(now);
  updateMainLight(hasPower);
}

void EmergencyLightSystem::startAlert(unsigned long now) {
  _alertActive = true;
  _alertStartMs = now;
  _lastBlinkMs = now;
  _redLedState = true;
  digitalWrite(Config::PIN_RED_LED, HIGH);
}

void EmergencyLightSystem::updateAlert(unsigned long now) {
  if (!_alertActive) return;

  // Через 5 секунд вимикаємо мерехтіння
  if (now - _alertStartMs >= Config::BLINK_DURATION_MS) {
    _alertActive = false;
    _redLedState = false;
    digitalWrite(Config::PIN_RED_LED, LOW);
    return;
  }

  // Перемикаємо стан кожні 500 мс
  if (now - _lastBlinkMs >= Config::BLINK_INTERVAL_MS) {
    _lastBlinkMs = now;
    _redLedState = !_redLedState;
    digitalWrite(Config::PIN_RED_LED, _redLedState ? HIGH : LOW);
  }
}

void EmergencyLightSystem::updateMainLight(bool hasPower) {
  if (hasPower) {
    digitalWrite(Config::PIN_MAIN_LIGHT, LOW);
    return;
  }

  int ldrValue = analogRead(Config::PIN_LDR);
  bool isDark = (ldrValue > Config::DARKNESS_THRESHOLD);
  digitalWrite(Config::PIN_MAIN_LIGHT, isDark ? HIGH : LOW);
}