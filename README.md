# Pico Projects

Experiments for the Raspberry Pi Pico 2 W (RP2350) — small demo-style projects
built with the [official Raspberry Pi Pico extension for VS Code](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico)
and the Pico SDK.

Each project is a self-contained Pico SDK CMake project with USB-CDC stdio.
New projects drop straight into this repo as their own top-level folder with
their own README and photos of the setup.

## Projects

A growing set — check each project folder for what it does, the wiring, and
the build notes. They range from simple LED demos to analog sensors, and
each is self-contained: open the folder in VS Code, compile, copy the
resulting `.uf2` onto the Pico's flash drive, and watch it print on the USB
serial monitor.

## Requirements

- A Raspberry Pi Pico 2 W
- VS Code + the Raspberry Pi Pico extension (downloads the SDK + toolchain)
- On macOS: `xcode-select --install`

## Building & uploading

1. Open the project folder you want in VS Code
2. The extension auto-configures CMake — click the one-click compile button
3. Copy `build/<name>.uf2` onto the Pico's BOOTSEL USB drive
4. Open a USB serial monitor (`/dev/tty.usbmodem*` on macOS, `/dev/ttyACM*`
   on Linux) to see the output

Output goes over USB-CDC stdio, so the baud rate is nominal — don't worry
about it.

## Layout

- One top-level folder per project — nothing shared between projects,
  each has its own `.gitignore` (`build/`) and its own README
- Root `.gitignore` covers `build/` and `.DS_Store` repo-wide