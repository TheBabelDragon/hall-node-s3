#pragma once
#include "can_ids.h"
#include "can_message_types.h"

typedef struct __attribute__((packed)) {
  uint8_t  version;
  uint8_t  type;
  uint8_t  source;
  uint8_t  target;
  uint16_t sequence;
  uint16_t length;
} FieldBusHeader;

typedef struct __attribute__((packed)) {
  uint8_t  node_id;
  uint8_t  protocol_ver;
  uint16_t firmware_ver;
  uint8_t  capabilities;
  uint8_t  reserved[3];
} FbNodeHello;

typedef struct __attribute__((packed)) {
  uint8_t  node_id;
  uint8_t  state;
  uint16_t error_flags;
  uint32_t uptime_ms;
} FbNodeStatus;

/** 10 Hall channels, normalized int16 (stub: ±1000 full scale placeholder). */
typedef struct __attribute__((packed)) {
  uint32_t network_time_us;
  uint16_t sample_seq;
  int16_t  h[10];
} FbHallFrame;

static inline uint32_t fb_id_hello(uint8_t src) {
  return fb_make_id(FB_PRIO_DISCOVERY, FB_MSG_NODE_HELLO, src, FB_NODE_BROADCAST);
}
static inline uint32_t fb_id_status(uint8_t src) {
  return fb_make_id(FB_PRIO_TELEMETRY, FB_MSG_NODE_STATUS, src, FB_NODE_BROADCAST);
}
static inline uint32_t fb_id_hall(uint8_t src) {
  return fb_make_id(FB_PRIO_SENSOR, FB_MSG_HALL_FRAME, src, FB_NODE_BROADCAST);
}
