/**
 * hall-node-s3 — Field Bus sensor node 0x03
 *
 * Stub Hall ×10 + NODE_HELLO / STATUS / HALL_FRAME on CAN-FD.
 */

#include <Arduino.h>
#include <Wire.h>
#include "drivers/hall_reader.h"
#include "field_bus/field_bus_node.h"

#ifndef FB_FIRMWARE_VER
#define FB_FIRMWARE_VER 1
#endif
#ifndef WIRE_SDA_PIN
#define WIRE_SDA_PIN 8
#endif
#ifndef WIRE_SCL_PIN
#define WIRE_SCL_PIN 9
#endif
#ifndef HALL_PERIOD_MS
#define HALL_PERIOD_MS 50
#endif

HallReader   hall;
FieldBusNode bus(FB_NODE_SENSOR);

static uint16_t sample_seq = 0;
static uint32_t last_hall_ms = 0;

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println(F("========================================"));
  Serial.println(F("  hall-node-s3  —  MetaField edge"));
  Serial.println(F("  node 0x03  Hall×10 (STUB)"));
  Serial.println(F("========================================"));

  Wire.begin(WIRE_SDA_PIN, WIRE_SCL_PIN);

  bus.begin();
  uint8_t caps = FB_CAP_SENSOR | FB_CAP_ADC;
  bus.sendHello(FB_FIRMWARE_VER, caps);

  if (!hall.begin()) {
    bus.setState(FB_STATE_ERROR);
  } else {
    bus.setState(FB_STATE_READY);
    bus.sendStatus(FB_STATE_READY);
  }
}

void loop() {
  bus.poll();

  uint32_t now = millis();
  if (now - last_hall_ms >= HALL_PERIOD_MS) {
    last_hall_ms = now;
    int16_t h[HallReader::NUM_CHANNELS];
    if (hall.readAll(h)) {
      uint32_t t = bus.hasTimeSync() ? bus.networkTimeUs() : (uint32_t)(millis() * 1000UL);
      bus.sendHallFrame(h, t, sample_seq++);
    }
  }
}
