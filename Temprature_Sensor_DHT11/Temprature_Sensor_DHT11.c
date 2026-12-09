#include <stdio.h>
#include "pico/stdlib.h"

#define DHT_PIN 15                                                               // GPIO15 (Pico 2 W) — keep clear of the onboard LED/power pins
#define SENSOR_TIMEOUT_US 5000                                                   // max per-edge timeout; failure returns false

static bool dht11_read(uint8_t *rh, int16_t *temp_c) {
    gpio_init(DHT_PIN);
    gpio_pull_up(DHT_PIN);   // sensor requires a pull-up on the data line

    // Host sends the start pulse: hold the line LOW for >= 18 ms
    gpio_set_dir(DHT_PIN, GPIO_OUT);
    gpio_put(DHT_PIN, 0);
    sleep_ms(20);
    gpio_set_dir(DHT_PIN, GPIO_IN);

    // After the host releases the line, the sensor pulls it LOW (~80us), then HIGH
    // (~80us), then sends 40 bits, each bit = ~50us LOW + a ~28us (0) or ~70us (1)
    // HIGH pulse. Track the edges and measure each HIGH pulse.
    uint8_t data[5] = {0, 0, 0, 0, 0};
    uint last = 1;   // rising edge state of the line after the start pulse
    int j = 0;       // number of bits read so far

    for (uint i = 0; i < 100; i++) {
        uint64_t t0 = time_us_64();
        while (gpio_get(DHT_PIN) == last) {
            if (time_us_64() - t0 >= SENSOR_TIMEOUT_US) {
                return false;   // sensor never responded / died mid-stream
            }
        }
        uint64_t pulse_us = time_us_64() - t0;
        last = gpio_get(DHT_PIN);

        // skip the first 3 edges (wake-up, response low ~80us, response high ~80us)
        // and the LOW pulse of each bit; only HIGH pulses (>16us threshold) carry data
        if (i >= 4 && (i % 2) == 0 && j < 40) {
            data[j / 8] = (uint8_t)((data[j / 8] << 1) | (pulse_us > 50 ? 1 : 0));
            j++;
        }
        if (j >= 40) {
            break;
        }
    }

    if (j < 40) {
        return false;
    }

    // Checksum: the low 8 bits of the first four bytes must equal the fifth byte
    if ((data[0] + data[1] + data[2] + data[3]) & 0xFF != data[4]) {
        return false;
    }

    // DHT11 encodes whole numbers (the fractional bytes are always 0)
    *rh = data[0];
    int16_t temp = (int16_t)(data[2] & 0x7F);
    if (data[2] & 0x80) {
        temp = -temp;
    }
    *temp_c = temp;

    return true;
}

int main(void) {
    stdio_init_all();

    while (1) {
        uint8_t rh;
        int16_t temp_c;

        if (dht11_read(&rh, &temp_c)) {
            printf("DHT11 read: Temperature = %d C | Humidity: %d%%\r\n\r\n", temp_c, rh);
        } else {
            printf("DHT11 read failed\r\n\r\n");
        }

        sleep_ms(2000);   // DHT11 can't measure faster than ~1 reading every 1-2 s
    }
}
