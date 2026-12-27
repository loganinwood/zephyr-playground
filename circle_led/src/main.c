/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

/* 200 msec = 0.2 sec */
#define SLEEP_TIME_MS   200

/* Look up an LED by its devicetree node label. */
#define LED(label) GPIO_DT_SPEC_GET(DT_NODELABEL(label), gpios)

/* Clockwise around the ring */
static const struct gpio_dt_spec leds[] = {
		LED(red_led_3), LED(orange_led_5), LED(green_led_7), LED(blue_led_9),
		LED(red_led_10), LED(orange_led_8), LED(green_led_6), LED(blue_led_4),
};
#define LED_COUNT ARRAY_SIZE(leds)

int main(void)
{
	int ret;
	int current_led = 0;
	bool led_state = true;

	for (int i = 0; i < LED_COUNT; ++i) {
		if (!gpio_is_ready_dt(&leds[i])) {
			return 0;
		}
		ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
		if (ret < 0) {
			return 0;
		}
	}
	while (1) {
		ret = gpio_pin_toggle_dt(&leds[current_led]);
		if (ret < 0) {
			return 0;
		}

		led_state = !led_state;
		printf("LED state: %s\n", led_state ? "ON" : "OFF");
		k_msleep(SLEEP_TIME_MS);
		ret = gpio_pin_toggle_dt(&leds[current_led]);
		if (ret < 0) {
			return 0;
		}
		current_led = (current_led + 1) % LED_COUNT;
	}
	return 0;
}
