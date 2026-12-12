#include <unity.h>
#include "Arduino.h"
#include "config.h"
#include "EmergencyLightSystem.h"

EmergencyLightSystem sys;

void setUp() {
  MockArduino::reset();
  sys = EmergencyLightSystem();
}

void tearDown() {}

// 1. На старті все вимкнено, навіть якщо живлення вже відсутнє
void test_initial_state_all_off() {
  MockArduino::setDigitalInput(Config::PIN_POWER_SENSE, LOW);
  sys.begin();
  sys.update();

  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_RED_LED));
  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_MAIN_LIGHT));
}

// 2. Коли є основне живлення (HIGH), основне світло вимкнене навіть у темряві
void test_main_light_off_when_power_high_and_dark() {
  MockArduino::setDigitalInput(Config::PIN_POWER_SENSE, HIGH);
  MockArduino::setAnalogInput(Config::PIN_LDR, Config::DARKNESS_THRESHOLD + 500);
  sys.begin();
  sys.update();

  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_MAIN_LIGHT));
}

// 3. Коли живлення зникло (LOW), але на вулиці світло — основне світло не вмикається
void test_main_light_off_when_power_low_and_bright() {
  MockArduino::setDigitalInput(Config::PIN_POWER_SENSE, LOW);
  MockArduino::setAnalogInput(Config::PIN_LDR, Config::DARKNESS_THRESHOLD - 500);
  sys.begin();
  sys.update();

  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_MAIN_LIGHT));
}

// 4. Коли живлення зникло (LOW) і темно — вмикається основне світло, а при появі HIGH одразу гасне
void test_main_light_on_in_dark_and_off_when_power_restored() {
  MockArduino::setDigitalInput(Config::PIN_POWER_SENSE, LOW);
  MockArduino::setAnalogInput(Config::PIN_LDR, Config::DARKNESS_THRESHOLD + 500);
  sys.begin();
  sys.update();

  TEST_ASSERT_EQUAL(HIGH, MockArduino::getDigitalOutput(Config::PIN_MAIN_LIGHT));

  // Повертаємо живлення HIGH -> має вимкнутися миттєво
  MockArduino::setDigitalInput(Config::PIN_POWER_SENSE, HIGH);
  sys.update();

  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_MAIN_LIGHT));
}

// 5. Перехід HIGH -> LOW запускає мерехтіння червоного LED кожні 500 мс протягом 5 секунд
void test_red_led_blinks_500ms_for_5_seconds_on_power_loss() {
  MockArduino::setDigitalInput(Config::PIN_POWER_SENSE, HIGH);
  MockArduino::setAnalogInput(Config::PIN_LDR, 100); // Навіть якщо світло
  MockArduino::setMillis(1000);
  sys.begin();
  sys.update();

  // Імітуємо зникнення живлення (HIGH -> LOW) на 1000-й мс
  MockArduino::setDigitalInput(Config::PIN_POWER_SENSE, LOW);
  sys.update();
  TEST_ASSERT_EQUAL(HIGH, MockArduino::getDigitalOutput(Config::PIN_RED_LED));

  // Через 499 мс ще горить
  MockArduino::advanceMillis(499);
  sys.update();
  TEST_ASSERT_EQUAL(HIGH, MockArduino::getDigitalOutput(Config::PIN_RED_LED));

  // На 500-й мс гасне
  MockArduino::advanceMillis(1);
  sys.update();
  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_RED_LED));

  // Ще через 500 мс (1000 мс від старту тривоги) знову загоряється
  MockArduino::advanceMillis(500);
  sys.update();
  TEST_ASSERT_EQUAL(HIGH, MockArduino::getDigitalOutput(Config::PIN_RED_LED));

  // Через 5000 мс від початку події (t = 6000 мс) тривога завершується, LED гасне
  MockArduino::setMillis(6000);
  sys.update();
  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_RED_LED));

  // Надалі залишається вимкненим
  MockArduino::advanceMillis(500);
  sys.update();
  TEST_ASSERT_EQUAL(LOW, MockArduino::getDigitalOutput(Config::PIN_RED_LED));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_initial_state_all_off);
  RUN_TEST(test_main_light_off_when_power_high_and_dark);
  RUN_TEST(test_main_light_off_when_power_low_and_bright);
  RUN_TEST(test_main_light_on_in_dark_and_off_when_power_restored);
  RUN_TEST(test_red_led_blinks_500ms_for_5_seconds_on_power_loss);
  return UNITY_END();
}