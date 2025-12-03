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
/*
static const struct gpio_dt_spec led3 = GPIO_DT_SPEC_GET(DT_NODELABEL(red_led_3), gpios);
static const struct gpio_dt_spec led4 = GPIO_DT_SPEC_GET(DT_NODELABEL(blue_led_4), gpios);
static const struct gpio_dt_spec led5 = GPIO_DT_SPEC_GET(DT_NODELABEL(orange_led_5), gpios);
static const struct gpio_dt_spec led6 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec led7 = GPIO_DT_SPEC_GET(DT_NODELABEL(green_led_7), gpios);
static const struct gpio_dt_spec led8 = GPIO_DT_SPEC_GET(DT_NODELABEL(orange_led_8), gpios);
static const struct gpio_dt_spec led9 = GPIO_DT_SPEC_GET(DT_NODELABEL(blue_led_9), gpios);
static const struct gpio_dt_spec led10 = GPIO_DT_SPEC_GET(DT_NODELABEL(red_led_10), gpios);
*/

static const struct gpio_dt_spec btn = GPIO_DT_SPEC_GET(BTN_NODE, gpios);

static struct gpio_callback btn_cb_data;

// static bool led_state = false;
int direction = 1;

void btn_handler(const struct device *port, struct gpio_callback *cb, gpio_port_pins_t pins)
{
	direction *= -1;
}

int main(void)
{
	int ret;
	//	const struct gpio_dt_spec leds[] = {led3, led4};//, led5, led6,
	//	led7, led8, led9, led10};

	printk("Starting sample\n");

	const struct gpio_dt_spec leds[] = {
		GPIO_DT_SPEC_GET(DT_NODELABEL(red_led_3), gpios),
		GPIO_DT_SPEC_GET(DT_NODELABEL(blue_led_4), gpios),
		GPIO_DT_SPEC_GET(DT_NODELABEL(green_led_6), gpios),
		GPIO_DT_SPEC_GET(DT_NODELABEL(orange_led_8), gpios),
		GPIO_DT_SPEC_GET(DT_NODELABEL(red_led_10), gpios),      
		GPIO_DT_SPEC_GET(DT_NODELABEL(blue_led_9), gpios),
		GPIO_DT_SPEC_GET(DT_NODELABEL(green_led_7), gpios),
		GPIO_DT_SPEC_GET(DT_NODELABEL(orange_led_5), gpios),
	};
	int idx = 0, size = 8; //sizeof(leds);
	//	const struct gpio_dt_spec chosen = led10;

	for (int i = 0; i < size; ++i)
		if (!gpio_is_ready_dt(&leds[i]))
			return 0;

	if (!gpio_is_ready_dt(&btn)) {
		return 0;
	}

	for (int i = 0; i < size; ++i) {
		ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
		if (ret < 0) {
			return 0;
		}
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
		if (idx < 0)
			idx = size - 1;
		else if (idx >= size)
			idx = 0;
		
		//		ret = gpio_pin_set_dt(&leds[idx], 1);
		ret = gpio_pin_toggle_dt(&leds[idx]);
		if (ret < 0) {
			return 0;
		}
		k_msleep(100);
	    	ret = gpio_pin_toggle_dt(&leds[idx]);
		idx += direction;

		printf("LED idx: %d\n", idx);
	}
	return 0;
}
