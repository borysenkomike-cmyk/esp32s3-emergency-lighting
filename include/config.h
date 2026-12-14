#pragma once
#include <Arduino.h>

namespace Config {
  constexpr uint8_t PIN_POWER_SENSE = 8;  // Сигнальний вхід 3.3V (INPUT_PULLDOWN)
  constexpr uint8_t PIN_RED_LED     = 5;  // Червоний сигнальний LED
  constexpr uint8_t PIN_MAIN_LIGHT  = 6;  // Основний світловий елемент
  constexpr uint8_t PIN_LDR         = 7;  // Фоторезистор (ADC1)
// Параметри АЦП
  constexpr uint8_t ADC_RESOLUTION_BITS = 12;  // Розрядність
  constexpr unsigned long BLINK_INTERVAL_MS = 500;   // Період мерехтіння червоного LED
  constexpr unsigned long BLINK_DURATION_MS = 5000;  // Загальна тривалість індикації
  constexpr int DARKNESS_THRESHOLD = 1000;
}