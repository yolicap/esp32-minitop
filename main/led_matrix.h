#ifndef _LED_MATRIX_H_
#define _LED_MATRIX_H_

#include "esp_err.h"
#include "esp_log.h"

static const char *TAG_LEDS = "LED_INFO";

typedef struct {
    uint8_t row;
    uint8_t col;
    uint8_t led_r;
    uint8_t led_g;
    uint8_t led_b;
} pixel_t;

void led_matrix_init();

void led_matrix_write_led(uint16_t idx, uint8_t pwm_val);

#endif