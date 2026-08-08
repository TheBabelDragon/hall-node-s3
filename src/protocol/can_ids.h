#pragma once
#include <stdint.h>

#define FB_NODE_HOST      0x01
#define FB_NODE_OPTICAL   0x02
#define FB_NODE_SENSOR    0x03
#define FB_NODE_ACTUATOR  0x04
#define FB_NODE_COMPUTE   0x05
#define FB_NODE_EXPANSION 0x06
#define FB_NODE_BROADCAST 0x00

#define FB_PRIO_EMERGENCY 0
#define FB_PRIO_CONTROL   1
#define FB_PRIO_TIME      2
#define FB_PRIO_SENSOR    3
#define FB_PRIO_TELEMETRY 4
#define FB_PRIO_DISCOVERY 5
#define FB_PRIO_DEBUG     6

static inline uint32_t fb_make_id(uint8_t prio, uint8_t type, uint8_t src, uint8_t dst) {
  return ((uint32_t)(prio & 7) << 26) |
         ((uint32_t)type << 18) |
         ((uint32_t)src << 10) |
         ((uint32_t)dst << 2);
}

static inline uint8_t fb_id_type(uint32_t id) { return (uint8_t)((id >> 18) & 0xFF); }
static inline uint8_t fb_id_src(uint32_t id)  { return (uint8_t)((id >> 10) & 0xFF); }
static inline uint8_t fb_id_dst(uint32_t id)  { return (uint8_t)((id >> 2) & 0xFF); }
