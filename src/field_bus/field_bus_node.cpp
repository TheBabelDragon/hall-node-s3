#include "field_bus_node.h"

#ifndef FB_SPI_SCK
#define FB_SPI_SCK  12
#endif
#ifndef FB_SPI_MOSI
#define FB_SPI_MOSI 11
#endif
#ifndef FB_SPI_MISO
#define FB_SPI_MISO 13
#endif
#ifndef FB_SPI_CS
#define FB_SPI_CS   10
#endif
#ifndef FB_SPI_INT
#define FB_SPI_INT  14
#endif
#ifndef FB_HEARTBEAT_MS
#define FB_HEARTBEAT_MS 500
#endif

#if defined(FB_USE_MCP2518FD)
  #include <SPI.h>
  #include <ACAN2517FD.h>
  static ACAN2517FD can(FB_SPI_CS, SPI, FB_SPI_INT);
#endif

FieldBusNode::FieldBusNode(uint8_t node_id) : node_id_(node_id) {}

bool FieldBusNode::begin() {
#if defined(FB_USE_MCP2518FD)
  SPI.begin(FB_SPI_SCK, FB_SPI_MISO, FB_SPI_MOSI, FB_SPI_CS);
  ACAN2517FDSettings settings(
      ACAN2517FDSettings::OSC_20MHz,
      500 * 1000UL,
      DataBitRateFactor::x4);
  const uint32_t err = can.begin(settings, [] { can.isr(); });
  if (err != 0) {
    Serial.print(F("[FieldBus] MCP2518FD begin error 0x"));
    Serial.println(err, HEX);
    online_ = false;
    return true;
  }
  online_ = true;
  Serial.print(F("[FieldBus] online CAN-FD node=0x"));
  Serial.println(node_id_, HEX);
#else
  online_ = false;
  Serial.println(F("[FieldBus] MCP2518FD disabled — define FB_USE_MCP2518FD"));
#endif
  return true;
}

bool FieldBusNode::transmit(uint32_t can_id, const uint8_t *data, uint8_t len) {
  if (!online_) return false;
  if (len > MAX_FRAME) len = MAX_FRAME;
#if defined(FB_USE_MCP2518FD)
  CANFDMessage msg;
  msg.id = can_id;
  msg.ext = true;
  msg.len = len;
  memcpy(msg.data, data, len);
  return can.tryToSend(msg);
#else
  (void)can_id; (void)data; (void)len;
  return false;
#endif
}

bool FieldBusNode::sendHello(uint16_t firmware_ver, uint8_t capabilities) {
  uint8_t buf[MAX_FRAME];
  size_t hdr = fb_pack_header(buf, FB_MSG_NODE_HELLO, node_id_, FB_NODE_BROADCAST,
                              seq_++, sizeof(FbNodeHello));
  size_t pl = fb_pack_hello(buf + hdr, node_id_, firmware_ver, capabilities);
  bool ok = transmit(fb_id_hello(node_id_), buf, (uint8_t)(hdr + pl));
  Serial.print(F("[FieldBus] NODE_HELLO caps=0x"));
  Serial.println(capabilities, HEX);
  return ok;
}

bool FieldBusNode::sendStatus(uint8_t state, uint16_t error_flags) {
  state_ = state;
  uint8_t buf[MAX_FRAME];
  size_t hdr = fb_pack_header(buf, FB_MSG_NODE_STATUS, node_id_, FB_NODE_BROADCAST,
                              seq_++, sizeof(FbNodeStatus));
  size_t pl = fb_pack_status(buf + hdr, node_id_, state, error_flags, millis());
  return transmit(fb_id_status(node_id_), buf, (uint8_t)(hdr + pl));
}

bool FieldBusNode::sendHallFrame(const int16_t h[10], uint32_t network_time_us,
                                 uint16_t sample_seq) {
  uint8_t buf[MAX_FRAME];
  size_t hdr = fb_pack_header(buf, FB_MSG_HALL_FRAME, node_id_, FB_NODE_BROADCAST,
                              seq_++, sizeof(FbHallFrame));
  size_t pl = fb_pack_hall(buf + hdr, network_time_us, sample_seq, h);
  return transmit(fb_id_hall(node_id_), buf, (uint8_t)(hdr + pl));
}

void FieldBusNode::handleFrame(uint32_t id, const uint8_t *data, uint8_t len) {
  FieldBusHeader hdr;
  if (len >= sizeof(FieldBusHeader) && fb_unpack_header(data, len, &hdr)) {
    if (hdr.target != FB_NODE_BROADCAST && hdr.target != node_id_) return;
    if (hdr.type == FB_MSG_TIME_SYNC && len >= sizeof(FieldBusHeader) + 4) {
      memcpy(&network_time_us_, data + sizeof(FieldBusHeader), 4);
      time_synced_ = true;
    } else if (hdr.type == FB_MSG_EMERGENCY_STOP) {
      state_ = FB_STATE_DEGRADED;
      Serial.println(F("[FieldBus] EMERGENCY_STOP"));
    }
    return;
  }
  (void)id;
}

void FieldBusNode::poll() {
#if defined(FB_USE_MCP2518FD)
  if (!online_) return;
  CANFDMessage msg;
  while (can.receive(msg)) {
    if (msg.ext) handleFrame(msg.id, msg.data, msg.len);
  }
  uint32_t now = millis();
  if (now - last_heartbeat_ms_ >= FB_HEARTBEAT_MS) {
    last_heartbeat_ms_ = now;
    sendStatus(state_);
  }
#endif
}
