#include "hall_reader.h"
#include <math.h>

bool HallReader::begin() {
  ready_ = true;
  Serial.println(F("[Hall] STUB reader — 10 channels synthetic"));
  Serial.println(F("[Hall] replace HallReader::readAll with real sensors when wired"));
  return true;
}

bool HallReader::readAll(int16_t *out) {
  if (!ready_ || !out) return false;

  // Slow spatial-ish pattern so a scope/log is not pure noise
  const float t = millis() * 0.001f;
  for (int i = 0; i < NUM_CHANNELS; ++i) {
    float phase = t * 2.0f + i * 0.6f;
    float v = sinf(phase) * 400.0f + cosf(phase * 0.37f + i) * 120.0f;
    out[i] = (int16_t)constrain((int)v, -1000, 1000);
  }
  return true;
}
