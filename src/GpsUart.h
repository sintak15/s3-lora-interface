#pragma once
#include <stddef.h>
#include <stdint.h>

namespace GpsUart {
constexpr bool validTestRxPin(int pin, int normalPin, int radioPin, int txPin) {
  return pin >= 0 && (pin == normalPin || pin == radioPin || pin == txPin);
}
constexpr bool validTxForRx(int rxPin, int txPin, bool enabled) {
  return !enabled || (txPin >= 0 && rxPin != txPin);
}
constexpr bool receiverControlAvailable(bool ublox, int txPin, bool txEnabled) {
  return ublox && txPin >= 0 && txEnabled;
}
constexpr bool validBaud(uint32_t baud) {
  return baud == 4800 || baud == 9600 || baud == 19200 || baud == 38400 ||
         baud == 57600 || baud == 115200 || baud == 230400 ||
         baud == 460800 || baud == 921600;
}

// Software pulse observation, with unsigned arithmetic across micros() wrap.
struct LineSample {
  uint32_t start = 0, previous = 0, lastEdge = 0;
  uint32_t highUs = 0, lowUs = 0, edges = 0, minPulseUs = 0, maxPulseUs = 0;
  uint32_t widths[32]{};
  size_t widthCount = 0;
  bool level = false, initialLevel = false;
  constexpr void begin(uint32_t now, bool initial) {
    *this = LineSample{};
    start = previous = lastEdge = now;
    level = initialLevel = initial;
  }
  constexpr void observe(uint32_t now, bool nextLevel) {
    const uint32_t elapsed = now - previous;
    if (level) highUs += elapsed; else lowUs += elapsed;
    if (nextLevel != level) {
      const uint32_t width = now - lastEdge;
      if (edges) { // first interval starts at an arbitrary point in a pulse
        if (widthCount < 32) widths[widthCount++] = width;
        if (width && (!minPulseUs || width < minPulseUs)) minPulseUs = width;
        if (width > maxPulseUs) maxPulseUs = width;
      }
      ++edges;
      lastEdge = now;
    }
    previous = now;
    level = nextLevel;
  }
};

// Keep the most recent wire bytes, including binary and malformed NMEA.
struct Capture {
  static constexpr size_t CAPACITY = 256;
  uint8_t bytes[CAPACITY]{};
  size_t next = 0, size = 0;
  uint32_t total = 0, printable = 0, zero = 0;
  constexpr void clear() { next = size = 0; total = printable = zero = 0; }
  constexpr void add(uint8_t byte) {
    bytes[next] = byte;
    next = (next + 1) % CAPACITY;
    if (size < CAPACITY) ++size;
    ++total;
    if ((byte >= 32 && byte <= 126) || byte == '\r' || byte == '\n') ++printable;
    if (!byte) ++zero;
  }
  constexpr uint8_t at(size_t index) const {
    return index < size ? bytes[(next + CAPACITY - size + index) % CAPACITY] : 0;
  }
};
} // namespace GpsUart
