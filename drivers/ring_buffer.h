#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>

typedef struct {
    uint8_t *buf;
    volatile uint8_t head;
    volatile uint8_t tail;
    uint8_t size;

} ring_buffer_t;

void rb_init(volatile ring_buffer_t *rb, uint8_t *storage, uint8_t size);

uint8_t rb_push(volatile ring_buffer_t *rb, uint8_t data);
uint8_t rb_pop(volatile ring_buffer_t *rb, uint8_t *data);

uint8_t rb_available(volatile const ring_buffer_t *rb);
uint8_t rb_free(volatile const ring_buffer_t *rb);

#endif
