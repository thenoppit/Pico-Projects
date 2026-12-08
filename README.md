# Pico Projects

Small experiments for the Raspberry Pi Pico 2 W (RP2350), built with the
[official Raspberry Pi Pico extension for VS Code](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico)
and the Pico SDK.

## Projects

### Blinky
Blinks the on-board LED via the Wireless chip (`CYW43_WL_GPIO_LED_PIN`).
Closes/opens via `cyw43_arch_gpio_put()` in a loop — around 1 Hz.

### Temprature_Sensor_DHT11
Skeleton for a DHT11 temperature/humidity reading project (not finished yet —
the generated project only prints "Hello, world!" with stdio disabled).
Wiring: DHT11 data pin → a Pico GPIO (e.g. GP15), 3V3, GND, with a pull-up.

## Requirements

- A Raspberry Pi Pico 2 W
- VS Code + the Raspberry Pi Pico extension (downloads the SDK + toolchain)
- On macOS: `xcode-select --install`

## Building & uploading

1. Open the project folder (e.g. `Blinky/`) in VS Code
2. The extension auto-configures CMake on open — click the compile button (status bar)
3. Copy `build/<name>.uf2` onto the Pico's BOOTSEL USB drive

## Repo layout

- `Blinky/` — onboard LED blink demo
- `Temprature_Sensor_DHT11/` — DHT11 sensor skeleton (in progress)

Each project has its own `.gitignore` (`build/` and `!.vscode/*`). `.DS_Store`
is currently not ignored — consider adding it to the root `.gitignore`.
