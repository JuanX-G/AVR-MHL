#include "ring_buffer.h"
#include <stdint.h>

void rb_init(volatile ring_buffer_t *rb, uint8_t *storage, uint8_t size) {
    rb->buf = storage;
    rb->size = size;
    rb->head = 0;
    rb->tail = 0;
}

uint8_t rb_available(volatile const ring_buffer_t *rb) {
    return rb->head - rb->tail;
}

uint8_t rb_free(volatile const ring_buffer_t *rb) {
    return rb->size - (rb->head - rb->tail);
}

uint8_t rb_push(volatile ring_buffer_t *rb, uint8_t data) {
    if (rb_free(rb) == 0)
        return 0;

    rb->buf[rb->head & (rb->size - 1)] = data;
    rb->head++;

    return 1;
}

uint8_t rb_pop(volatile ring_buffer_t *rb, uint8_t *data) {
    if (rb_available(rb) == 0)
        return 0;

    *data = rb->buf[rb->tail & (rb->size - 1)];
    rb->tail++;

    return 1;
}
