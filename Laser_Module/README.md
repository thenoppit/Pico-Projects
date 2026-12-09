# Laser Module — Raspberry Pi Pico

Controls a 3-pin PWM-input laser module from a Pico (RP2040) using a
button and hardware PWM.

![Laser setup](Laser.jpeg)

## Hardware
- Raspberry Pi Pico (RP2040)
- 3-pin laser module (VCC / GND / control)
- Push button (active-low)

## Wiring
| Pico | Connects to |
|------|-------------|
| GP13 (PWM) | Laser control pin (+ optional 10kΩ pull-down to GND) |
| VCC (check your module's spec — many are 5V) | Laser VCC |
| GND | Laser GND & button leg |
| GP14 (input + internal pull-up) | Button other leg |

## Features
- Boot-safe: laser held off until PWM is enabled at 0% duty
- Button press toggles the laser ON/OFF (full duty)
- Press-event detection with 20 ms debounce
- USB CDC serial logging (115200 baud) of press events + laser state

> Note: PWM is only actively used for on/off right now; OFF/ON/BLINK/STROBE
> mode cycling (Step 4) is planned next.

## Build & flash
```
git clone <sdk>   # if not installed
# build via VS Code "Compile Project" task, or:
ninja -C build
```
Then open a serial monitor at 115200 baud and flash with `picotool load -x build/Laser_Module.uf2`.

## Safety
- Never look into the beam. Keep it mounted and aimed only at safe targets/equipment.
- Check the module's voltage spec — do not power a 5V module from the Pico's 3.3V pin.
- Keep someone clear of the beam path while testing.

## Pins
- GP13 → laser control (PWM output)
- GP14 → button (input, internal pull-up, active-low)