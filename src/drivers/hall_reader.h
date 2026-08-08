#pragma once
#include <Arduino.h>

/**
 * HallReader — 10-channel magnetic field snapshot.
 *
 * STUB: returns slow synthetic values so the bus path can be proven
 * before the analog front-end is wired. Replace readReal() with ADS / mux / etc.
 */
class HallReader {
public:
  static constexpr int NUM_CHANNELS = 10;

  bool begin();
  /** Fill out[10] with int16 placeholder scale (~±1000). */
  bool readAll(int16_t *out);

private:
  bool ready_ = false;
};
