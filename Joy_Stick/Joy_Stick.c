#include <stdio.h>
#include "pico/stdlib.h"
#include <hardware/adc.h>


#define VRy_PIN 27
#define VRx_PIN 26
#define SW_PIN 28

int main() {
    stdio_init_all();        /* makes printf work over USB */

    adc_init();
    adc_gpio_init(VRx_PIN);  /* GPIO26 -> analog input */
    adc_gpio_init(VRy_PIN);  /* GPIO27 -> analog input */

    while (true) {
        adc_select_input(0);      /* GPIO26 -> ADC channel 0 */
        uint16_t vx = adc_read();

        adc_select_input(1);      /* GPIO27 -> ADC channel 1 */
        uint16_t vy = adc_read();

        printf("VRx: %4u   VRy: %4u\r\n", vx, vy);
        sleep_ms(100);
    }
}