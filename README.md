# amoled-fish-tank

Interactive 3D parallax fish tank for the **Waveshare ESP32-S3-Touch-AMOLED-2.06** smartwatch board, featuring **QMI8658** gyroscope dynamic perspective, **Boids** 3D fish schooling, bubbles/caustics ambience, and **FT3168** touch interaction.

为 **微雪 Waveshare ESP32-S3-Touch-AMOLED-2.06** 彩屏手表打造的轻量级 3D 视差鱼缸开源项目。

## Highlights / 特性

- **Route A: 3D Coordinates + 2.5D Hybrid Rendering** — Real 3D perspective projection for the tank walls, depth fog, bubbles, and schooling fish, tuned for smooth **30–40 FPS** without a GPU.
- **Gyroscope Dynamic Perspective** — `QMI8658` 6-axis IMU fused via complementary/Madgwick filter (Pitch & Roll mapped to parallax camera offset, avoiding yaw drift).
- **3D Boids Schooling** — Cohesion, alignment, separation, tank-wall avoidance, and tail-swish animation.
- **AMOLED-Friendly Palette** — Deep dark-blue aquatic scene that enhances depth contrast while keeping AMOLED power draw low.
- **Touch & Motion Interaction (Planned)** — Tap to feed or scatter fish (`FT3168`), shake to burst bubbles.

## Target Hardware / 目标硬件

| Component | Specification |
| --- | --- |
| MCU | ESP32-S3R8 (dual-core Xtensa LX7 @ 240 MHz, 512 KB SRAM) |
| Memory | 32 MB Flash, 8 MB PSRAM |
| Display | 2.06" AMOLED, 410×502, `CO5300` (QSPI, column offset 22) |
| Touch | `FT3168` capacitive touch (I2C `0x38`) |
| IMU | `QMI8658` 6-axis accelerometer + gyroscope (I2C) |
| PMIC | `AXP2101` (I2C `0x34`, `ALDO2` 3.3V for `DSI_PWR_EN`) |

Full pinout and hardware notes: [docs/hardware.md](docs/hardware.md).

## Architecture / 架构

See [docs/architecture.md](docs/architecture.md) for the dual-core task split, coordinate system, rendering pipeline, and QSPI DMA buffering plan.

## Repository Layout / 目录结构

```text
amoled-fish-tank/
├── docs/
│   ├── architecture.md   # 3D/2.5D rendering & dual-core design
│   └── hardware.md       # Waveshare ESP32-S3-Touch-AMOLED-2.06 pinout
├── firmware/
│   ├── CMakeLists.txt
│   └── main/
│       ├── CMakeLists.txt
│       └── main.c
├── LICENSE
└── README.md
```

## Roadmap / 开发计划

- [ ] Bring up `AXP2101` + `CO5300` QSPI AMOLED display driver
- [ ] Bring up `QMI8658` IMU reading and Pitch/Roll complementary filter
- [ ] Implement 3D perspective tank wireframe/walls driven by IMU parallax
- [ ] Implement 3D Boids fish school with depth fog and tail animation
- [ ] Add rising bubbles, subtle caustics, and deep-sea lighting gradient
- [ ] Add `FT3168` touch feeding / scattering and shake-to-bubble trigger
- [ ] Tune QSPI DMA double-stripe buffering and measure FPS / power draw

## License

[MIT](LICENSE)
