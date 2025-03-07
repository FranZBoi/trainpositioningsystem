/*
 * Examples.c
 *
 *  Created on: Feb 22, 2025
 *      Author: Tom Andrivet
 */
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include "Example_UART.h"
#include "Example_RCWL-1601.h"
#include "Example_RCWL-1601-v2.h"

#define MODE 3


int main(void) {

	switch (MODE) {
	case 1:
		main_uart();
		break;
	case 2:
		main_rcwl();
		break;
	case 3:
		main_rcwl_v2();
		break;
	}

    return 0;
}
