# Sine Wave Generator — Raspberry Pi Pico 2 W

A 1 kHz sine wave generated with **zero CPU work while running**: a PWM slice
streams a 256-entry sine table into its compare register over DMA, one sample
per PWM period. The pin outputs a ~256 kHz square wave whose duty cycle
traces the sine; an RC low-pass reconstructs the analog waveform, which is
captured live on the Pokit Meter.

| Breadboard setup | Pokit scope capture |
| --- | --- |
| ![Bench setup](Pico-Proj-Sinewave.jpeg) | ![Scope capture](Pico-Proj-Sinewave-sageti.jpeg) |

*Measured on the Pokit oscilloscope: 1000.98 Hz, ≈1.35 Vpp (0.48 V RMS),
500 mV/Div AC @ 500 µs/Div.*

## How it works

- **PWM** — GP22 (physical pin 29) drives a PWM channel at
  `f_sys / (wrap + 1)` ≈ **256 kHz**. `wrap` is computed from the system clock
  so 256 PWM periods = one sine cycle → **1 kHz** output.
- **Sine table** — 256 × `uint16_t` duty values (512 bytes, 512-byte aligned),
  built at boot from `SINE_CENTER + SINE_AMPLITUDE · sin(θ)`.
- **DMA** — a channel copies the table into the PWM compare register on every
  counter wrap (`DREQ = pwm_get_dreq(slice)`). Read-side **ring mode** (2⁹)
  plus **self-trigger** on table end makes the wave loop forever without any
  CPU intervention — `main()` prints a banner over USB and then sleeps.
- **Filtering** — the pin is still a square wave, so an RC low-pass does the
  smoothing. This project uses the no-capacitor trick: a **330 k series
  resistor** feeding the measurement input, whose own capacitance (plus a few
  pF of lead) forms the filter pole. With real capacitors, the code comments
  suggest a proper two-stage filter (2 × 1.5 k + 2 × 10 n).

## Hardware

| Item | Purpose |
| --- | --- |
| Raspberry Pi Pico 2 W (RP2350) | Sine source (no DAC — PWM + DMA instead) |
| Breadboard + USB-C cable | Prototyping + power |
| 330 kΩ resistor (orange–orange–yellow) | Series filter resistor |
| Pokit Meter + probe leads | Oscilloscope / measurement (1 MΩ input) |

### Wiring

| From | To |
| --- | --- |
| GP22 (pin 29) | Resistor leg 1 |
| Resistor leg 2 | Node → Pokit red probe (alligator clip) |
| GND (pin 28 or 38) | Pokit black lead |
| USB-C | Power + serial console (115200 baud, USB CDC) |

## Firmware tuning

All in `Sine_wave.c`:

| Macro | Default | Meaning |
| --- | --- | --- |
| `SINE_PIN` | `22u` | Output GPIO (pin 29; slice/channel resolved at runtime) |
| `SINE_HZ` | `1000u` | Sine output frequency (carrier = `SINE_HZ × NUM_SAMPLES`) |
| `NUM_SAMPLES` | `256u` | Table entries = PWM periods per sine cycle |
| `SINE_CENTER` | `0.5f` | DC bias as a fraction of the 3.3 V rail |
| `SINE_AMPLITUDE` | `0.5f` | Peak amplitude as a fraction of the rail (0.5 = full 0–3.3 V swing at the pin) |

## Build & flash

1. VS Code + the **Raspberry Pi Pico** extension with **Pico SDK 2.3.1**
   installed (toolchain `13_2_Rel1`, board preset `pico2_w`).
2. Open this folder → **Build**. Output lands in `build/` as
   `Sine_wave.elf` / `.uf2` / `.hex` / `.dis`.
3. Hold **BOOTSEL**, plug in the Pico, drag `build/Sine_wave.uf2` onto the
   `RPI-RP2` drive.
4. Probe GP22 (pin 29) — expect a 1 kHz sine. The USB serial console prints
   the actual frequency and pin swing at boot.

## Troubleshooting

- **Jagged or "messy" trace** — you're seeing the 256 kHz carrier ripple, not
  a broken wave. Slow the timebase (ripple averages out), increase series R,
  or build the proper RC filter. Very fast timebases on the Pokit can also
  alias the residual carrier.
- **Flat line** — check the UF2 actually flashed, the probe is on the node
  *after* the resistor, and GP22 isn't claimed elsewhere.
- **Frequency off** — `SINE_HZ` depends on `clk_sys` (150 MHz default); the
  boot message over USB prints the real value.

## Repository layout

```
Sine_wave/
├── Sine_wave.c            # PWM + DMA sine generator (the whole project)
├── CMakeLists.txt         # pico2_w, SDK 2.3.1, links hardware_pwm/dma/clocks + m
├── pico_sdk_import.cmake  # SDK bootstrap
├── Pico-Proj-Sinewave.jpeg        # bench photo
├── Pico-Proj-Sinewave-sageti.jpeg # scope capture
└── build/                 # build output (.uf2 lives here)
```