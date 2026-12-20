# Joystick

Reads a 2-axis analog joystick on a Raspberry Pi Pico and prints the
values over USB serial.

![Joystick wiring](RPI%20Pico%20joy.jpeg)

## Hardware

### Parts

- Raspberry Pi Pico (or Pico W)
- Analog joystick module (2-axis, with push button — the common PS2-style module)
- 4 male-to-female jumper wires (or a breadboard)

### Wiring

![Joystick wiring](<RPI Pico joy.jpeg>)

| Joystick pin | Pico pin  | Function              | Notes                                  |
|--------------|-----------|-----------------------|----------------------------------------|
| VRx          | GP26      | X-axis (analog)       | ADC channel 0                          |
| VRy          | GP27      | Y-axis (analog)       | ADC channel 1                          |
| SW           | GP28      | Push button (digital) | Not read yet — see [Planned](#planned) |
| VCC          | 3V3 (OUT) | Power                 | Module reads ~0–3.3 V on both axes     |
| GND          | GND       | Ground                |                                        |

> **Note:** GP28 can double as ADC channel 2, but it's used here as a
> plain digital input for the button. The axes idle near the midpoint
> (~2048) and swing toward 0 or 4095 as you tilt the stick.

## Software

- C, built with [pico-sdk](https://github.com/raspberrypi/pico-sdk)
- Polls both axes every 100 ms and prints raw ADC values (0–4095)

```
VRx: 2048   VRy: 3412
```

## Build & flash

TODO: add your build commands / VS Code Pico extension steps.

## Planned

- [ ] Button (SW) handling with debounce
- [ ] Calibrate axes / center deadzone
- [ ] Direction detection (up/down/left/right)