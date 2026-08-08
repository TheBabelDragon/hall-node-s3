#pragma once
#include <stdint.h>

/* Keep in sync with TheBabelDragon/field-bus protocol/can_message_types.h */

#define FB_PROTOCOL_VERSION 1

#define FB_MSG_NODE_HELLO     0x01
#define FB_MSG_NODE_STATUS    0x03
#define FB_MSG_TIME_SYNC      0x10
#define FB_MSG_EMERGENCY_STOP 0x2F
#define FB_MSG_HALL_FRAME     0x43
#define FB_MSG_SENSOR_DATA    0x40

#define FB_CAP_SENSOR  (1u << 0)
#define FB_CAP_ADC     (1u << 1)
#define FB_CAP_GPIO    (1u << 2)

#define FB_STATE_BOOT     0
#define FB_STATE_READY    1
#define FB_STATE_DEGRADED 2
#define FB_STATE_ERROR    3
