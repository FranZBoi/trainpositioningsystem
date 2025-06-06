/*
 * RCWL.c
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */
#include <stdlib.h>
#include <stdio.h>
#include "LPC17xx.h"
#include "time.h"
#include "RCWL.h"

static rcwl_instance rcwls[20];
static uint32_t rcwls_index = 0;
static uint8_t flag = 0;

uint8_t getflag() {
	return flag;
}

void setflag(uint8_t f) {
	flag = f;
}

void EINT3_IRQHandler(void) {
	uint32_t r = LPC_GPIOINT->IO0IntStatR >> 22;

	if (r & 1) {
		LPC_GPIOINT->IO0IntClr = 1 << 22;
		flag = 1;
		return;
	}

	for (uint32_t i = 0; i < rcwls_index; i++) {
		rcwl_instance *instance = &rcwls[i];

		// Echo is HIGH, start mesure
		uint32_t rise = LPC_GPIOINT->IO0IntStatR >> instance->echo_pin;

		if (rise & 1) {
			LPC_GPIOINT->IO0IntClr = 1 << instance->echo_pin;

			instance->echo_start = time_current();
			return;
		}

		uint32_t fall = LPC_GPIOINT->IO0IntStatF >> instance->echo_pin;

		// Echo is LOW, mesure finished
		if (fall & 1) {
			LPC_GPIOINT->IO0IntClr = 1 << instance->echo_pin;

			instance->echo_end = time_current();
		}
	}

	uint32_t rise = LPC_GPIOINT->IO0IntStatR;
	uint32_t fall = LPC_GPIOINT->IO0IntStatF;

	if (rise != 0) {
		LPC_GPIOINT->IO0IntClr = rise;
		printf("Error: Unregistered interruption EINT3 catched and quittanced (rise: %d)\n", rise);
	}

	if (fall != 0) {
		LPC_GPIOINT->IO0IntClr = fall;
		printf("Error: Unregistered interruption EINT3 catched and quittanced (fall: %d)\n", rise);
	}
}

rcwl_instance *rcwl_init(uint32_t echo_pin, uint32_t trigger_pin) {

	rcwl_instance instance = {
		.echo_pin = echo_pin,
		.trigger_pin = trigger_pin,
		.echo_start = 0,
		.echo_end = 0,
		.echo_duration = 0
	};

	rcwls[rcwls_index++] = instance;

	// Set ECHO as input
	LPC_GPIO0->FIODIR &= ~(1 << echo_pin);

	// Set TRIG as output
	LPC_GPIO0->FIODIR |= 1 << trigger_pin;

	// Set TRIG low initially
	LPC_GPIO0->FIOCLR |= 1 << trigger_pin;

	// Add interruptions on echo pin
	LPC_GPIOINT->IO0IntEnR |= 1 << echo_pin;
	LPC_GPIOINT->IO0IntEnF |= 1 << echo_pin;
	NVIC_EnableIRQ(EINT3_IRQn);

	return &rcwls[rcwls_index - 1];
}

void rcwl_reset(rcwl_instance *instance) {
	instance->echo_start = 0;
	instance->echo_end = 0;
	instance->echo_duration = 0;
}

void rcwl_trigger_on(rcwl_instance *instance) {
	rcwl_reset(instance);

	// Output 10us (min) HIGH on TRIG pin
	LPC_GPIO0->FIOPIN |= 1 << instance->trigger_pin;
}

void rcwl_trigger_off(rcwl_instance *instance) {
	LPC_GPIO0->FIOCLR |= 1 << instance->trigger_pin;
}

void rcwl_trigger(rcwl_instance *instance) {
	rcwl_trigger_on(instance);
	delay_us(10);
	rcwl_trigger_off(instance);
}

bool rcwl_wait(rcwl_instance *instance) {

	uint32_t time = time_current();

	uint32_t max_time = time + RCWL_WAIT_TIMEOUT;

	while (instance->echo_end <= 0 && time_current() < max_time) { ; }

	return instance->echo_end <= 0;
}

