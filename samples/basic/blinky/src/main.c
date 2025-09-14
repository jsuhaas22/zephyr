/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS   1000

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)

/* The devicetree node identifier for the "sw0" alias, aka user button */
#define BTN_NODE DT_ALIAS(sw0)

/*
 * A build error on these lines means your board is unsupported.
 * See the sample documentation for information on how to fix this.
 */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec btn = GPIO_DT_SPEC_GET(BTN_NODE, gpios);

static struct gpio_callback btn_cb_data;

static bool led_state = false;

void btn_handler(const struct device *port, struct gpio_callback *cb, gpio_port_pins_t pins)
{
	led_state = !led_state;
}

int main(void)
{
	int ret;

	if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&btn)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&btn, GPIO_INPUT);
	if (ret < 0) {
		return 0;
	}

	ret = gpio_pin_interrupt_configure_dt(&btn, GPIO_INT_EDGE_TO_ACTIVE);
	if (ret) {
		return 0;
	}

	gpio_init_callback(&btn_cb_data, btn_handler, BIT(btn.pin));
	gpio_add_callback(btn.port, &btn_cb_data);

	while (1) {
		ret = gpio_pin_set_dt(&led, led_state ? 1 : 0);
		if (ret < 0) {
			return 0;
		}

		printf("LED state: %s\n", led_state ? "ON" : "OFF");
	}
	return 0;
}
