#include "interrupt_uart_buffer.h"
#ifdef INTERRUPT_UART_CEN
#include <avr/io.h>
#include <stdint.h>
#include <avr/interrupt.h>
#include <stdbool.h>
#include <util/atomic.h>
#include "../ring_buffer/ring_buffer.h"

extern volatile ring_buffer_t uart_rx;
extern volatile ring_buffer_t uart_tx;

ISR(USART_RXC_vect) {
    uint8_t status = UCSRA;
    uint8_t data   = UDR;

    if (status & ((1<<FE) | (1<<DOR) | (1<<PE)))
    {
        return;
    }

    rb_push(&uart_rx, data);
}

ISR(USART_UDRE_vect) {
    uint8_t c;

    if (rb_pop(&uart_tx, &c)) {
        UDR = c;
    }
    else {
        UCSRB &= ~(1 << UDRIE);
    }
}

void int_uart_init(uint32_t baud) {
    uint16_t ubrr = (F_CPU / 16UL / baud) - 1;

    UBRRH = (uint8_t)(ubrr >> 8);
    UBRRL = (uint8_t)ubrr;

    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    UCSRB = (1 << RXEN)  | (1 << TXEN)  | (1 << RXCIE);
    UCSRA = 0;
}

uint16_t int_uart_write(const uint8_t *data, uint16_t len) {
    uint16_t sent = 0;

    while (sent < len) {
        ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
            if (!rb_push(&uart_tx, data[sent]))
                break;

            sent++;
        }
    }

    UCSRB |= (1 << UDRIE);

    return sent;
}

void int_uart_write_blocking(const uint8_t *data, uint16_t len) {
    uint16_t i;

    for (i = 0; i < len; i++) {
        while (!rb_push(&uart_tx, data[i]));
    }

    UCSRB |= (1 << UDRIE);
}

void int_uart_print(const char *s) {
    while (*s) {
        while (!rb_push(&uart_tx, *s++));
    }

    UCSRB |= (1 << UDRIE);
}

uint8_t int_uart_read(uint8_t *data) {
    return rb_pop(&uart_rx, data);
}

bool int_uart_available(void) {
    return rb_available(&uart_rx);
}

#endif
