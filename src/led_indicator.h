#ifndef LED_INDICATOR_H
#define LED_INDICATOR_H

#include <stdint.h>

#define LED_GPIO_NUM 8

typedef enum {
    LED_STATE_OFF,
    LED_STATE_ON,
    LED_STATE_BLINK_SLOW,
    LED_STATE_BLINK_FAST,
    LED_STATE_BLINK_ERROR
} led_state_t;

void led_init(void);
void led_set_state(led_state_t state);
led_state_t led_get_state(void);

#endif
