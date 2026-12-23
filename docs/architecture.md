# Architecture: Route A (3D Coordinates + 2.5D Hybrid Rendering)

## Design Goals

- Target **30–40 FPS** at native `410×502` RGB565 resolution on `ESP32-S3R8` (no GPU).
- Crisp, low-latency **gyroscope parallax** feeling like looking into a miniature glass tank.
- Dark, deep-water palette tailored to **AMOLED** contrast and low power draw.

## Performance Budget

- Full RGB565 framebuffer: `410 × 502 × 2 = 411,640 bytes` (~402 KiB).
- Double buffering in PSRAM (`~804 KiB`), with small internal-SRAM DMA bounce buffers for striped QSPI transfers.
- Avoid full-screen per-pixel alpha blending and heavy per-triangle Z-buffer rasterization on the CPU.

## Dual-Core Task Split

| Core | Responsibilities | Target Rate |
| --- | --- | --- |
| **Core 0** | `QMI8658` sampling & complementary/Madgwick filter, 3D Boids simulation, bubble particles, `FT3168` touch events, shake detection | 100–200 Hz (IMU), 30–60 Hz (sim) |
| **Core 1** | Perspective projection, depth sorting, layered 2.5D/vector rendering, QSPI DMA display flush | 30–40 FPS |

## Rendering Layers (Back to Front)

1. **Deep-water gradient background** — Fast horizontal-band RGB565 fill (dark teal-navy to near-black at the bottom).
2. **Back tank wall & subtle caustics** — 3D perspective quad + low-cost procedural/LUT caustic shimmer.
3. **Floor plane & perspective grid/sand hints** — Projected 3D lines/particles giving strong depth cues under tilt.
4. **Midground props** — Simple swaying kelp/coral silhouettes projected at fixed depth planes.
5. **Depth-sorted 3D entities** — Boids fish school and rising bubbles sorted back-to-front:
   - Position and velocity live in true 3D tank space `[-1, 1] × [-1, 1] × [0, depth]`.
   - Each fish renders as a scaled, oriented multi-segment silhouette or pre-rendered sprite with procedural tail wag and **depth fog** toward the water color.
6. **Front glass frame & subtle specular highlight** — Thin projected border and moving reflection streak tied to IMU Pitch/Roll.

## Camera & IMU Mapping

- Use accelerometer + gyroscope fusion (complementary filter or Madgwick AHRS) for **Pitch** and **Roll**.
- Map `(roll, pitch)` through a soft clamping curve (`tanh` or cubic easing) to the virtual eye offset `(eye_x, eye_y)` with mild low-pass smoothing.
- Ignore raw integrated **Yaw** for the primary window perspective so the tank never drifts off-center over time.
