# Target Hardware: Waveshare ESP32-S3-Touch-AMOLED-2.06

Reference: [waveshareteam/ESP32-S3-Touch-AMOLED-2.06](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.06) (commit `30f3b23b3d4bb38d32f7d0cddffb66759668a855`).

## Core Specifications

| Item | Detail |
| --- | --- |
| SoC | ESP32-S3R8 (QFN56 rev0.2), dual-core Xtensa LX7 up to 240 MHz |
| Internal Memory | 512 KB SRAM, 384 KB ROM |
| External Memory | 32 MB Flash, 8 MB embedded 3.3V PSRAM |
| Wireless | 2.4 GHz 802.11b/g/n Wi-Fi, Bluetooth 5 LE |
| Display | 2.06" AMOLED, 410×502, 16.7M colors, 600 cd/m², 100000:1 contrast |
| Display Controller | `CO5300` over QSPI (column offset `22`, SH8601-compatible init) |
| Touch Controller | `FT3168` capacitive touch over I2C (`0x38`, ID `0x03`) |
| PMIC | `AXP2101` over I2C (`0x34`), `ALDO2` 3.3V drives `DSI_PWR_EN` |
| IMU | `QMI8658` 6-axis (3-axis accel + 3-axis gyro) over I2C |
| RTC | `PCF85063` over I2C |
| Audio | `ES8311` codec, `ES7210` ADC |
| Storage | MicroSD slot |
| USB | Type-C (native USB Serial/JTAG, `VID_303A` / `PID_1001`) |
| Battery | 3.7 V MX1.25 connector |

## GPIO Pin Mapping

| Function | GPIO | Notes |
| --- | --- | --- |
| I2C SDA / SCL | `15` / `14` | Shared by AXP2101, FT3168, QMI8658, PCF85063 |
| Display QSPI D0 / D1 / D2 / D3 | `4` / `5` / `6` / `7` | |
| Display CLK / CS / RST / TE | `11` / `12` / `8` / `13` | |
| Touch RST / INT | `9` / `38` | `GPIO38` cannot directly wake from RTC deep sleep |
| IMU INT | `21` | `QMI8658` interrupt |
| RTC INT | `39` | `PCF85063` interrupt |
| BOOT button | `0` | Active-low |
| PWR button | `10` | Active-high (`PWRON -> SYS_OUT -> GPIO10` inverter) |
| SD MOSI / SCK / MISO / CS | `1` / `2` / `3` / `17` | |
| Audio MCLK / SCLK / LRCK | `16` / `41` / `45` | |
| Audio ASDOUT / DSDIN / PA_CTRL | `42` / `40` / `46` | |

## Hardware Notes

- `PWR` button (`GPIO10`) is **active-high** due to an on-board inverter, not active-low.
- `ALDO2` (3.3 V) on `AXP2101` must be enabled before initializing the `CO5300` display.
- `CO5300` requires a **column offset of 22** for the 410×502 active panel area.
- Because the 6-axis `QMI8658` has no magnetometer, map camera parallax primarily to **Pitch and Roll** to avoid horizontal yaw drift.
