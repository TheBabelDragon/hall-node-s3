#pragma once
#include "can_protocol.h"
#include <string.h>

static inline size_t fb_pack_header(uint8_t *buf, uint8_t type, uint8_t src,
                                    uint8_t dst, uint16_t seq, uint16_t len) {
  FieldBusHeader *h = (FieldBusHeader *)buf;
  h->version = FB_PROTOCOL_VERSION;
  h->type = type;
  h->source = src;
  h->target = dst;
  h->sequence = seq;
  h->length = len;
  return sizeof(FieldBusHeader);
}

static inline bool fb_unpack_header(const uint8_t *buf, size_t n, FieldBusHeader *out) {
  if (n < sizeof(FieldBusHeader) || !out) return false;
  memcpy(out, buf, sizeof(FieldBusHeader));
  return out->version == FB_PROTOCOL_VERSION;
}

static inline size_t fb_pack_hello(uint8_t *buf, uint8_t node, uint16_t fw, uint8_t caps) {
  FbNodeHello *p = (FbNodeHello *)buf;
  p->node_id = node;
  p->protocol_ver = FB_PROTOCOL_VERSION;
  p->firmware_ver = fw;
  p->capabilities = caps;
  p->reserved[0] = p->reserved[1] = p->reserved[2] = 0;
  return sizeof(FbNodeHello);
}

static inline size_t fb_pack_status(uint8_t *buf, uint8_t node, uint8_t state,
                                    uint16_t err, uint32_t uptime) {
  FbNodeStatus *p = (FbNodeStatus *)buf;
  p->node_id = node;
  p->state = state;
  p->error_flags = err;
  p->uptime_ms = uptime;
  return sizeof(FbNodeStatus);
}

static inline size_t fb_pack_hall(uint8_t *buf, uint32_t t_us, uint16_t seq,
                                  const int16_t h[10]) {
  FbHallFrame *p = (FbHallFrame *)buf;
  p->network_time_us = t_us;
  p->sample_seq = seq;
  memcpy(p->h, h, sizeof(p->h));
  return sizeof(FbHallFrame);
}
