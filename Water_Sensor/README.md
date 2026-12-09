# Water Level Sensor

Reads an analog water level sensor and prints raw value, voltage, and percentage over USB serial.

![Water sensor connected to Pico 2 W](Water_sensor_pic.jpeg)

## What it does

Polls the sensor every 500 ms and prints:

    Raw:  512   Voltage: 1.48 V   Level: 52%

## Wiring

- Sensor S → GPIO26 (ADC input 0)
- + → 3V3
- - → GND

GPIO26 is one of the ADC pins on the Pico 2 W (ADC0). GPIO29 is not usable — it's reserved for VSYS monitoring.

## Calibration

The `DRY_RAW` and `WET_RAW` constants at the top of `Water_Sensor.c` should be set to the actual raw ADC values you measure when the sensor is dry and when fully wet. The printed percentage is interpolated between them, clamped at 0–100%.

## How to build & upload

1. Open the project folder in VS Code
2. Click the compile button in the status bar
3. Copy `build/Water_Sensor.uf2` onto the Pico's boot drive
4. Open a USB serial monitor to see the readings