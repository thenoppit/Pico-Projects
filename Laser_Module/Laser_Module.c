#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"

#define GPIO_BUTTON 14
#define GPIO_LASER 13

#define TICK_MS 10
#define DEBOUNCE 2   // 20 ms

static bool button_state(void)
{
    return !gpio_get(GPIO_BUTTON);   // active-low: pressed = LOW
}

int main(void)
{
    stdio_init_all();
    sleep_ms(2000);   // give USB serial time to enumerate

    // Laser: GP13 must drive PWM. Configure it but hold it off
    // (0% duty) before enabling the slice, so it can't fire at boot.
    uint slice = pwm_gpio_to_slice_num(GPIO_LASER);
    gpio_set_function(GPIO_LASER, GPIO_FUNC_PWM);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_wrap(&config, 255);   // duty range 0..255
    pwm_init(slice, &config, false);     // configure but not started
    pwm_set_gpio_level(GPIO_LASER, 0);   // 0% duty = off
    pwm_set_enabled(slice, true);        // start counting

    // Button: input with internal pull-up. The button connects GP14 to GND,
    // so the pin reads HIGH (released) and LOW (pressed).
    gpio_init(GPIO_BUTTON);
    gpio_set_dir(GPIO_BUTTON, GPIO_IN);
    gpio_pull_up(GPIO_BUTTON);

    printf("Laser test ready. Press the button to toggle the laser.\n");

    bool laser_on = false;
    bool stable = button_state();
    int debounce_ticks = 0;

    for (;;) {
        bool raw = button_state();
        if (raw != stable) {
            if (++debounce_ticks >= DEBOUNCE) {
                stable = raw;
                debounce_ticks = 0;
                if (raw) {   // toggle on PRESS, not on release
                    laser_on = !laser_on;
                    pwm_set_gpio_level(GPIO_LASER, laser_on ? 255 : 0);
                    printf("LASER %s\n", laser_on ? "ON" : "OFF");
                }
            }
        } else {
            debounce_ticks = 0;
        }
        sleep_ms(TICK_MS);
    }
}
