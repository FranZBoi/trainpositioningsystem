#include "circular_buffer.h"

void circbuf_init(volatile struct circbuf *cbuf) {
	cbuf->ptr_read = 0;
	cbuf->ptr_write = 0;
}

void circbuf_put_str(volatile struct circbuf *cbuf, char *str) {
    while (*str) {
        circbuf_put(cbuf, (uint8_t)*str);
        str++;
    }
}

void circbuf_put(volatile struct circbuf *cbuf, uint8_t elem) {
    uint16_t next = (cbuf->ptr_write + 1) % BUFSIZE;

	cbuf->data[cbuf->ptr_write] = elem;

	cbuf->ptr_write = next;
}

void circbuf_put_array(volatile struct circbuf *cbuf, uint8_t *elems, uint32_t length) {
    for (uint32_t i = 0; i < length; i++)
    	circbuf_put(cbuf, elems[i]);
}

uint8_t circbuf_get(volatile struct circbuf *cbuf) {
    if (cbuf->ptr_read == cbuf->ptr_write) {
        return 0;
    }

    uint8_t elem = cbuf->data[cbuf->ptr_read];

    cbuf->ptr_read = (cbuf->ptr_read + 1) % BUFSIZE;

    return elem;
}

uint16_t circbuf_count(volatile struct circbuf *cbuf) {
    if (cbuf->ptr_write >= cbuf->ptr_read) {
        return cbuf->ptr_write - cbuf->ptr_read;
    }
    return BUFSIZE - (cbuf->ptr_read - cbuf->ptr_write);
}

void circbuf_clear(volatile struct circbuf *cbuf) {
    cbuf->ptr_write = 0;
    cbuf->ptr_read = 0;
}
