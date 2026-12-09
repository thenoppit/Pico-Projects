#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/stdio_usb.h"

#define TRIG_PIN 14 // GPIO pin for the trigger signal
#define ECHO_PIN 15 // GPIO pin for the echo signal

#define ECHO_TIMEOUT_US 30000UL

uint32_t measure_echo_us(void) {
    gpio_put(TRIG_PIN, 1);
    sleep_us(20);          // HC-SR04 needs a >=10us trigger pulse
    gpio_put(TRIG_PIN, 0);

    uint32_t start = time_us_32();
    while (!gpio_get(ECHO_PIN)) {
        if (time_us_32() - start > ECHO_TIMEOUT_US) return 0;   // echo never rose
    }
    uint32_t rise = time_us_32();
    while (gpio_get(ECHO_PIN)) {
        if (time_us_32() - rise > ECHO_TIMEOUT_US) return 1;      // echo stuck high
    }
    return time_us_32() - rise;                        // echo duration in µs
}

int main(void) {
    stdio_init_all();

    // Wait for the USB CDC link so the initial prints aren't discarded
    while (!stdio_usb_connected()) {
        sleep_ms(50);
    }

    gpio_init(TRIG_PIN);
    gpio_set_dir(TRIG_PIN, GPIO_OUT);
    gpio_init(ECHO_PIN);
    gpio_set_dir(ECHO_PIN, GPIO_IN);
    gpio_pull_down(ECHO_PIN);

    while (1) {
        uint32_t t = measure_echo_us();
        if (t == 0) printf("no echo (no rising edge)\r\n");
        else if (t == 1) printf("echo stuck high (never fell)\r\n");
        else        printf("distance: %.2f cm\r\n", t * 0.01715f);
        sleep_ms(250);
    }
}
