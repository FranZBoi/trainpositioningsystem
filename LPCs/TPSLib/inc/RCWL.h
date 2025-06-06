/*
 * RCWL.h
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */

#ifndef RCWL_H_
#define RCWL_H_
#include <stdbool.h>

#define RCWL_WAIT_TIMEOUT 40000 // in us

typedef struct {
	uint32_t echo_pin;
	uint32_t trigger_pin;
	uint32_t echo_start;
	uint32_t echo_end;
	uint32_t echo_duration;
} rcwl_instance;

void setflag(uint8_t f);
uint8_t getflag();
rcwl_instance *rcwl_init(uint32_t echo_pin, uint32_t trigger_pin);

void rcwl_reset(rcwl_instance *instance);

void rcwl_trigger(rcwl_instance *instance);
void rcwl_trigger_on(rcwl_instance *instance);
void rcwl_trigger_off(rcwl_instance *instance);

bool rcwl_wait(rcwl_instance *instance);

#endif /* RCWL_H_ */
