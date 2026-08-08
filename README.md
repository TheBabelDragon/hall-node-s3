# hall-node-s3

**ESP32-S3 Hall-array edge node** for the MetaField physical loop.

```
Hall ×10 → (ADC / front-end TBD) → ESP32-S3 → CAN-FD (MCP2518FD) → Zybo / bus
```

| Item | Value |
|------|--------|
| Field Bus node ID | **0x03** (Sensor) |
| Channels | **10** Hall (stub values until wired) |
| Bus | CAN-FD via MCP2518FD ([field-bus](https://github.com/TheBabelDragon/field-bus)) |

## Status

**Stub.** Emits `NODE_HELLO` / `NODE_STATUS` and a compact `HALL_FRAME` placeholder.  
Replace `HallReader` with real ADC path when the ten sensors are on the desk.

## Build

```bash
pio run -t upload
pio device monitor
```

Enable MCP2518FD in `platformio.ini` (`FB_USE_MCP2518FD`) when the module is wired — same SPI defaults as optical-body-s3.

## Sibling

- [optical-body-s3](https://github.com/TheBabelDragon/optical-body-s3) — optical node 0x02  
- [arty-realtime](https://github.com/TheBabelDragon/arty-realtime) — Zybo / FT601 / integration  
- [field-bus](https://github.com/TheBabelDragon/field-bus) — shared protocol  
