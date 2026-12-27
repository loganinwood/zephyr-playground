/*
 * SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#include <inttypes.h>
#include <zephyr/drivers/led.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)

#if DT_NODE_HAS_STATUS_OKAY(DT_PARENT(LED0_NODE))
static const struct led_dt_spec led0 = LED_DT_SPEC_GET(LED0_NODE);
#else
static const struct led_dt_spec led0;
#endif

static K_SEM_DEFINE(pressed, 0, 1);
static volatile uint32_t press_time;


static void button_input_cb(struct input_event *evt, void *user_data)
{
	if (evt->type != INPUT_EV_KEY && !evt->value) {
		return;
	}

	press_time = k_cycle_get_32();
	k_sem_give(&pressed);
}

INPUT_CALLBACK_DEFINE(NULL, button_input_cb, NULL);

int main(void)
{
	uint32_t start_time = 0;

	while (1) {
		// set start time
		// turn on light
		// wait for user to press button
		// print difference between end and start
		start_time = k_cycle_get_32();
		if (led0.dev != NULL) {
			led_set_brightness_dt(&led0, 100);
		}
		// how do we wait for button input
		k_sem_take(&pressed, K_FOREVER);
		if (start_time > press_time) {
			printf("False start! You hit the button before the led flashed!\n");
		} else {
			printf("You reacted in %d ms\n", k_cyc_to_ms_floor32(press_time - start_time));
		}
		if (led0.dev != NULL) {
			led_set_brightness_dt(&led0, 0);
		}
		k_msleep(200);
		k_sem_reset(&pressed);
		k_msleep(500 + k_cycle_get_32() % 3000);
	}

	return 0;
}
