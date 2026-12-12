#pragma once
#include <cstdint>
#include <cstring>

#define LOW 0
#define HIGH 1
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLDOWN 2

namespace MockArduino {
  struct State {
    uint8_t digital[64] = {0};
    int analog[64] = {0};
    unsigned long now = 0;
  };

  inline State& state() {
    static State s;
    return s;
  }

  inline void reset() {
    std::memset(state().digital, 0, sizeof(state().digital));
    std::memset(state().analog, 0, sizeof(state().analog));
    state().now = 0;
  }

  inline void setDigitalInput(uint8_t pin, uint8_t val) {
    state().digital[pin] = val;
  }

  inline int getDigitalOutput(uint8_t pin) {
    return state().digital[pin];
  }

  inline void setAnalogInput(uint8_t pin, int val) {
    state().analog[pin] = val;
  }

  inline void setMillis(unsigned long ms) {
    state().now = ms;
  }

  inline void advanceMillis(unsigned long deltaMs) {
    state().now += deltaMs;
  }
}

inline void pinMode(uint8_t, uint8_t) {}

inline void digitalWrite(uint8_t pin, uint8_t val) {
  MockArduino::state().digital[pin] = val;
}

inline int digitalRead(uint8_t pin) {
  return MockArduino::state().digital[pin];
}

inline int analogRead(uint8_t pin) {
  return MockArduino::state().analog[pin];
}

inline unsigned long millis() {
  return MockArduino::state().now;
}