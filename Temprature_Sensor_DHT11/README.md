# Temperature & Humidity Sensor (DHT11)

Reads temperature and humidity from a DHT11 sensor and prints it over USB serial.

![DHT11 connected to Pico 2 W](Picture_of_DHT11.jpeg)

## What it does

Polls the DHT11 every 2 seconds and prints:

    DHT11 read: Temperature = 22 C | Humidity: 57%

(or "DHT11 read failed" when the sensor doesn't respond cleanly)

## Wiring

- DHT11 data (S) → GPIO15
- VCC → 3V3
- GND → GND

The data line uses a pull-up (enabled in code via `gpio_pull_up`), so no external resistor is needed.

## How to build & upload

1. Open the project folder in VS Code
2. Click the compile button in the status bar
3. Copy `build/Temprature_Sensor_DHT11.uf2` onto the Pico's boot drive
4. Open a USB serial monitor (e.g. `screen /dev/cu.usbmodem... 115200`)

## Notes

- The DHT11 can't be read faster than ~1 reading per 1–2 s, so the loop waits 2 s
- The sensor checksum is validated — reads that don't check out print "failed"