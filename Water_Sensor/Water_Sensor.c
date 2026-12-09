#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

#define SENSOR_PIN 26   // GPIO26 corresponds to ADC0 on the Raspberry Pi Pico and its the one i used for this waterlevel sensor. 

#define DRY_RAW 0       // Set the raw dry and raw wet values based on what your measruing... 
#define WET_RAW 1000

int main()
{
    stdio_init_all();

    adc_init();
    adc_gpio_init(SENSOR_PIN);
    adc_select_input(0);         

    while (true)
    {
        uint16_t raw = adc_read();                 
        float voltage = (float)raw / 4095.0f * 3.3f;

        int level = (raw - DRY_RAW) * 100 / (WET_RAW - DRY_RAW);
        level = (level < 0) ? 0 : (level > 100) ? 100 : level;

        printf("Raw: %4u   Voltage: %.2f V   Level: %d%%\n", raw, voltage, level); // this will display the raw value, voltage and level percentage of the water sensor.

        sleep_ms(500);
    }
}