#include <stdio.h>
#include <math.h>
#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "hardware/dma.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"

// Sine wave generator on GP22 (physical pin 29, PWM slice 3 channel A).
//
// The pin is a ~256 kHz PWM square wave whose duty cycle steps through a
// 256 entry sine table, one table entry per PWM period (256 periods = one
// sine cycle => 1 kHz out). A DMA channel copies the table into the PWM
// compare register on every PWM counter wrap (DREQ), so the CPU does
// nothing while the wave runs.
//
// The pin itself is still a square wave: put an RC low pass filter behind
// it (e.g. 2 x 1.5k + 2 x 10n) to see a clean sine, or use the scope's own
// input capacitance through a big series resistor (see SINE_AMPLITUDE).

#define SINE_PIN        22u
#define SINE_HZ         1000u
#define NUM_SAMPLES     256u    // table entries = PWM periods per sine cycle

// Sine shape as fractions of the 3.3 V rail: DC bias and peak amplitude.
// 0.5 / 0.5 = full 0..3.3 V swing at the pin, which lands around 2.4 Vpp
// on the scope through a 330k series resistor (scope input = 1 M || ~20 pF,
// so the resistor plus that capacitance is the filter).
// Switch to 0.5 / 0.38f for a clean 2.5 Vpp sine once capacitors are
// available for a proper two stage RC filter.
#define SINE_CENTER     0.5f
#define SINE_AMPLITUDE  0.5f

#define PI_F            3.14159265f

static uint16_t sine_table[NUM_SAMPLES] __attribute__((aligned(512)));

int main() {
    stdio_init_all();

    const uint slice = pwm_gpio_to_slice_num(SINE_PIN);
    const uint chan = pwm_gpio_to_channel(SINE_PIN);
    const uint32_t clk = clock_get_hz(clk_sys);

    // One PWM period per table step: f_pwm = clk / (wrap + 1) and
    // f_sine = f_pwm / NUM_SAMPLES, so the PWM carrier is 256 kHz and the
    // sine comes out at 1 kHz.
    const uint32_t wrap = (clk + (NUM_SAMPLES * SINE_HZ) / 2) /
                          (NUM_SAMPLES * SINE_HZ) - 1;

    const float top = (float)wrap;
    for (uint i = 0; i < NUM_SAMPLES; i++) {
        float phase = 2.0f * PI_F * (float)i / (float)NUM_SAMPLES;
        float frac = SINE_CENTER + SINE_AMPLITUDE * sinf(phase);
        sine_table[i] = (uint16_t)(top * frac + 0.5f);
    }

    gpio_set_function(SINE_PIN, GPIO_FUNC_PWM);
    pwm_set_clkdiv_int_frac(slice, 1, 0);
    pwm_set_wrap(slice, (uint16_t)wrap);
    pwm_set_chan_level(slice, chan, (uint16_t)(top * SINE_CENTER));
    pwm_set_enabled(slice, true);

    // DMA: sine table -> PWM channel A compare register.
    // One 16 bit transfer per PWM wrap, read side wraps inside the 512
    // byte table (ring size 2^9), and the channel re-triggers itself when
    // the table runs out so the wave loops forever.
    const uint dma_ch = dma_claim_unused_channel(true);
    dma_channel_config c = dma_channel_get_default_config(dma_ch);
    channel_config_set_read_increment(&c, true);
    channel_config_set_write_increment(&c, false);
    channel_config_set_transfer_data_size(&c, DMA_SIZE_16);
    channel_config_set_dreq(&c, pwm_get_dreq(slice));
    channel_config_set_ring(&c, false, 9);
    dma_channel_configure(dma_ch, &c,
                          &pwm_hw->slice[slice].cc,
                          sine_table,
                          dma_encode_transfer_count_with_self_trigger(NUM_SAMPLES),
                          true);

    printf("Sine wave on GP%u (pin 29): %.1f Hz, %.1f Vpp at the pin\r\n",
           SINE_PIN,
           (double)clk / ((double)(wrap + 1) * NUM_SAMPLES),
           3.3f * 2.0f * SINE_AMPLITUDE);

    while (true) {
        sleep_ms(1000);
    }
}