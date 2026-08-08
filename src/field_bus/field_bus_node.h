#pragma once
#include <Arduino.h>
#include "protocol/can_protocol.h"
#include "protocol/can_codec.h"

class FieldBusNode {
public:
  static constexpr size_t MAX_FRAME = 64;

  explicit FieldBusNode(uint8_t node_id = FB_NODE_SENSOR);

  bool begin();
  void poll();

  bool sendHello(uint16_t firmware_ver, uint8_t capabilities);
  bool sendStatus(uint8_t state, uint16_t error_flags = 0);
  bool sendHallFrame(const int16_t h[10], uint32_t network_time_us, uint16_t sample_seq);

  bool isOnline() const { return online_; }
  void setState(uint8_t state) { state_ = state; }
  uint8_t state() const { return state_; }
  uint32_t networkTimeUs() const { return network_time_us_; }
  bool hasTimeSync() const { return time_synced_; }

private:
  uint8_t  node_id_;
  uint8_t  state_ = FB_STATE_BOOT;
  uint16_t seq_ = 0;
  bool     online_ = false;
  bool     time_synced_ = false;
  uint32_t network_time_us_ = 0;
  uint32_t last_heartbeat_ms_ = 0;

  bool transmit(uint32_t can_id, const uint8_t *data, uint8_t len);
  void handleFrame(uint32_t id, const uint8_t *data, uint8_t len);
};
