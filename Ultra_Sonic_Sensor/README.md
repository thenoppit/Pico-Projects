# Ultra Sonic Sensor — Pico 2 W Notes

## Overview

Measures distance with an HC-SR04-style ultrasonic sensor and prints the result to the USB serial monitor.

- **Board:** Raspberry Pi Pico 2 W (`pico2_w`), RP2350A (QFN-60)
- **Language:** C (C11), Raspberry Pi Pico SDK 2.3.1
- **Build:** CMake + Ninja (VS Code via the Raspberry Pi Pico extension)
- **Output:** USB-CDC stdio (`pico_enable_stdio_usb(1)`), NOT a hardware UART

## Wiring / Pinout

| Sensor pin (HC-SR04)        | Pico 2 W                    | Notes                                             |
| ---------------------------- | --------------------------- | ------------------------------------------------- |
| VCC (5V)                     | 5V / VBUS                   | Sensor needs ~4.5–5.5V — do NOT power from 3V3    |
| GND                          | GND                         | Common ground                                     |
| Trig                         | GPIO14 (Pico output)        | Pico drives <3.3V, fine for the 5V trigger input  |
| Echo                         | GPIO15 (Pico input, see below) |                                                |

![Ultrasonic sensor pinout](Image.jpeg)

**Echo voltage divider (required):** the Echo pin outputs 5V logic; Pico GPIO15 is 3.3V tolerant.

```
Echo ─────[1k]─────┬──── GPIO15
                   |
                  [2k]
                   |
                  GND
```

5V × 2k/(1k+2k) ≈ 3.3V. A blue/3.3V-compatible sensor variant can be used instead of the divider.

### GPIO15 notes

The SDK does **not** set pad pulls — this project enables a pull-down in `main()` (`gpio_pull_down(ECHO_PIN)`) so a loose wire reads low instead of floating.

GPIO14 and GPIO15 are free on the Pico 2 W — the wireless module uses GPIO23/24/25 and GPIO29 (and VSYS is typically ADC on GPIO29), so there is no conflict.

## How the sensor works (HC-SR04 pattern)

1. Pico drives Trig high for **20µs** (datasheet minimum is 10µs; 20µs is a safer margin), then low.
2. Wait for Echo to go high (30ms timeout — ~4m max range).
3. Wait for Echo to go low.
4. Measure how long Echo was high, in microseconds.
5. Convert: **distance (cm) = echo µs × 0.01715** (speed of sound 343 m/s, divide by 2 for round trip).

## Source layout (`Ultra_Sonic_Sensor.c`)

- `measure_echo_us()` — triggers, waits for echo rising/falling edge, returns echo width in µs:
  - `0` — echo never rose (bad trigger/sensor/wiring)
  - `1` — echo stuck high (timeout after rising edge)
  - `>1` — echo width in µs (distance is computed from this)
- `main()` — waits for the USB CDC link, configures the GPIOs (pull-down on Echo), then loops: measure → print → `sleep_ms(250)`.

Serial output examples:

```
no echo (no rising edge)
echo stuck high (never fell)
distance: 23.41 cm
```

## Build & flash

- **Compile:** `Ctrl+Shift+B` → "Compile Project" (ninja, `build/`)
- **Load to Pico:** "Run Project" task — `picotool load ... -fx`
- **Flash differently:** the "Flash" task uses OpenOCD (needs the Pico attached)
- `build/` is gitignored; `Ultra_Sonic_Sensor.c` is the only source file

## Serial monitor

Since output goes over **USB CDC**, not UART, the Pico appears as a CDC serial device:

- macOS: `/dev/tty.usbmodem*`
- Linux: `/dev/ttyACM*`
- Use: `picocom`, `screen`, Tera Term / serial plotter, or a terminal with a 115200 baud setting (the baud is nominal for CDC)

**Do not** open GP0/GP1 (the default UART) expecting output — stdio is USB-only as configured.

## Key files

| File | Purpose |
| ---- | ------- |
| `Ultra_Sonic_Sensor.c` | Main program (measure + print) |
| `CMakeLists.txt` | Project config — board `pico2_w`, USB stdio on |
| `.vscode/tasks.json` | Build / run / flash tasks |
| `build/` | Cached build output (gitignored) |

## Known gotchas / troubleshooting

1. **Board mismatch:** `CMakeLists.txt` sets `PICO_BOARD pico2_w`. If the physical board is anything other than a Pico 2 W, the binary will not run.
2. **Echo is 5V:** forget the voltage divider and the Pico reads garbage or the pin is damaged.
3. **Printing before USB connects:** USB CDC drops/lost output if the host hasn't connected yet — `main()` waits on `stdio_usb_connected()` before the first measurement cycle.
4. **Stale build:** the `.c` file must be recompiled and the Pico reloaded after edits — an old `.uf2`/elf will silently run stale code.
5. **Stale serial monitor:** a Pico that prints nothing simply isn't running (or the monitor is on the wrong port). An empty monitor — vs. `no echo (no rising edge)` — means different things; the latter means the code ran but the sensor never fired.
6. **Rebuild after edits:** edits to the source must be rebuilt AND reloaded — an old ELF will silently run stale code.
