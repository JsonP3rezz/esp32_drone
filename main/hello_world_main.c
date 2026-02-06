/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "driver/gpio.h"
#include "driver/ledc.h"


#define BLINK_GPIO 2

#define MOTOR_ONE 14
#define MOTOR_TWO 21
#define MOTOR_THREE 13
#define MOTOR_FOUR 15

#define GPIO_MOTOR_MASK ((1ULL << MOTOR_ONE) | (1ULL << MOTOR_TWO)|(1ULL << MOTOR_THREE)|(1ULL << MOTOR_FOUR))



static int s_motor_state = 0;


static void set_motor_state(void){
	gpio_set_level(MOTOR_ONE, s_motor_state);
	gpio_set_level(MOTOR_TWO, s_motor_state);
	gpio_set_level(MOTOR_THREE, s_motor_state);
	gpio_set_level(MOTOR_FOUR, s_motor_state);
}

gpio_config_t motor_gpio_conf = {
	.pin_bit_mask = GPIO_MOTOR_MASK,
	.mode = GPIO_MODE_OUTPUT,
	.pull_up_en = 0,
	.pull_down_en = 0,
	.intr_type = GPIO_INTR_DISABLE
};

void app_main(void)
{
    printf("Hello Drone!\n");

//initialize output pins for motors using bitmask//
//ESP_ERROR_CHECK halts the program if init fails//

	ESP_ERROR_CHECK(gpio_config(&motor_gpio_conf));
	printf("***** gpio config was successfull *****\n");
	gpio_dump_io_configuration(stdout, GPIO_MOTOR_MASK);
	
	// configure ledc timer
	ledc_timer_config_t ledc_timer = {
		.speed_mode = LEDC_LOW_SPEED_MODE,
		.timer_num = LEDC_TIMER_0,
		.duty_resolution = LEDC_TIMER_10_BIT,
		.freq_hz = 100,
		.clk_cfg = LEDC_AUTO_CLK
	};
	ledc_timer_config(&ledc_timer);

	ledc_channel_config_t ledc_channel = {
		.gpio_num = 14, 
		.speed_mode = LEDC_LOW_SPEED_MODE, 
		.channel = LEDC_CHANNEL_0,
		.timer_sel = LEDC_TIMER_0,
		.duty = 0, 
		.hpoint = 0
	};
	ledc_channel_config(&ledc_channel);
	

	ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 1024);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);	


	while (1){
		set_motor_state();
		vTaskDelay(pdMS_TO_TICKS(10000));
		s_motor_state = !s_motor_state;	
	}
}
