/*
 * circular_buffer.h
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */

#ifndef CIRCULAR_BUFFER_H_
#define CIRCULAR_BUFFER_H_

#include <stdint.h>

#define BUFSIZE 256

struct circbuf {
	uint16_t ptr_write;
	uint16_t ptr_read;
	uint8_t data[BUFSIZE];
};

/**
 * Initialize a circular buffer
 * @param cbuf	circular buffer context
 */
void circbuf_init(volatile struct circbuf *cbuf);

/**
 * Insert a string into the circular buffer
 * @param cbuf	circular buffer context
 * @param str	String to insert
 */
void circbuf_put_str(volatile struct circbuf *cbuf, char *str);

/**
 * Insert a floating-point value into the circular buffer
 * @param cbuf	circular buffer context
 * @param value	float to insert
 */
void circbuf_put_float(volatile struct circbuf *cbuf, float value);

void circbuf_put_array(volatile struct circbuf *cbuf, uint8_t *elems, uint32_t length);

/**
 * Add a new element to a circular buffer
 *
 * @param cbuf	circular buffer context
 * @param elem	new element to append
 */
void circbuf_put(volatile struct circbuf *cbuf, uint8_t elem);

/**
 * Get an element from a circular buffer
 *
 * @param cbuf	circular buffer context
 * @return		oldest element
 */
uint8_t circbuf_get(volatile struct circbuf *cbuf);

/**
 * Get the number of elements in a circular buffer
 *
 * @param cbuf	circular buffer context
 * @return		element count
 */
uint16_t circbuf_count(volatile struct circbuf *cbuf);

/**
 * Clear a circular buffer
 *
 * @param cbuf	circular buffer context
 */
void circbuf_clear(volatile struct circbuf *cbuf);

#endif /* CIRCULAR_BUFFER_H_ */
