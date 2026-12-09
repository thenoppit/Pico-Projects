# Pico Projects

Small experiments for the Raspberry Pi Pico 2 W (RP2350) — built with the
[official Raspberry Pi Pico extension for VS Code](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico)
and the Pico SDK 2.3.1. Each project is a self-contained CMake project with
USB-CDC stdio, one folder per project.

## Pico 2 W — pinout

<p align="center">
  <img src="pico2w_pinout_labelled.png" alt="Raspberry Pi Pico 2 W pinout — labelled diagram with USB at the bottom, pin 1 bottom-right, pin 40 bottom-left" width="60%">
</p>

*Pinout orientation: USB at the bottom, pin 1 bottom-right, pin 40
bottom-left. GPIO pins show their default peripheral options (most can be
remapped via the function-select / PIO). Green = GPIO, red = power, black =
GND, dark green = ADC, blue = I2C, pink = SPI, violet = UART, cream = control.*

| GPIO | ADC / special |
| ----- | ------------- |
| GPIO26–28 | ADC inputs (ADC0–2) |
| GPIO29 | VSYS — reserved for VSYS monitoring |
| GPIO15 | digital (used by DHT11 / HC-SR04 examples) — free |
| GPIO14 | digital — free |

## Building & uploading

1. Open the project folder you want in VS Code
2. The extension auto-configures CMake on open — click the compile button
3. Copy `build/<name>.uf2` onto the Pico's BOOTSEL USB drive
4. Open a USB serial monitor (`/dev/tty.usbmodem*` on macOS,
   `/dev/ttyACM*` on Linux)

Output goes over USB-CDC stdio, so any baud in the monitor is fine.

## Layout

- One top-level folder per project, each with its own CMakeLists.txt, source
  and README
- Repo-root `.gitignore` covers `build/` and `.DS_Store` everywhere
- The pinout image lives here at the repo root

## Requirements

- A Raspberry Pi Pico 2 W
- VS Code + the Raspberry Pi Pico extension
- On macOS: `xcode-select --install`