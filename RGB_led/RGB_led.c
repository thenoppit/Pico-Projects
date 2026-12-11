#include <stdio.h>
#include "pico/stdlib.h"

#define LED_Red 15
#define LED_Green 14
#define LED_Blue 13

#define Button 12
#define Tic_ms 10
#define debounce_time 2

// Each entry is {red, green, blue}. Adjust/extend as you like.
static const uint8_t colors[][3] = {
    {255, 0, 0},      // red
    {0, 255, 0},      // green
    {0, 0, 255},      // blue
};
#define COLOR_COUNT (sizeof(colors) / sizeof(colors[0]))

static void set_color(uint8_t r, uint8_t g, uint8_t b)
{
    // Common-cathode assumption: pin HIGH = channel on.
    // For common-anode, invert each output and read the channel as active-low.
    gpio_put(LED_Red, r > 0);
    gpio_put(LED_Green, g > 0);
    gpio_put(LED_Blue, b > 0);
}

int main()
{
    stdio_init_all();

    gpio_init(LED_Red);
    gpio_set_dir(LED_Red, GPIO_OUT);
    gpio_init(LED_Green);
    gpio_set_dir(LED_Green, GPIO_OUT);
    gpio_init(LED_Blue);
    gpio_set_dir(LED_Blue, GPIO_OUT);

    gpio_init(Button);
    gpio_set_dir(Button, GPIO_IN);
    gpio_pull_up(Button);

    size_t color_index = 0;
    set_color(colors[color_index][0], colors[color_index][1], colors[color_index][2]);

    uint32_t last_time = 0;
    int last_raw = gpio_get(Button);
    int stable_state = last_raw;  // 1 = not pressed (pulled up)
    uint32_t debounce_count = 0;

    while (1)
    {
        uint32_t now = to_ms_since_boot(get_absolute_time());
        if (now - last_time < Tic_ms)
            continue;
        last_time = now;

        int raw = gpio_get(Button);
        if (raw != last_raw)
        {
            last_raw = raw;
            debounce_count = 0;
        }
        else
        {
            if (debounce_count < debounce_time)
                debounce_count++;

            if (debounce_count >= debounce_time && raw != stable_state)
            {
                stable_state = raw;
                if (raw == 0)  // pressed (pulled up, so low = pressed)
                {
                    color_index = (color_index + 1) % COLOR_COUNT;
                    set_color(colors[color_index][0],
                              colors[color_index][1],
                              colors[color_index][2]);
                }
            }
        }
    }
}
