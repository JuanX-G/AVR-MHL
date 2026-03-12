#include "../../config.h"
_Static_assert(
    (UART_RX_BUFFER_SIZE != 0) &&
    ((UART_RX_BUFFER_SIZE & (UART_RX_BUFFER_SIZE - 1)) == 0),
    "UART_BUFFER_SIZE must be a power of 2"
);

_Static_assert(
    (UART_TX_BUFFER_SIZE != 0) &&
    ((UART_TX_BUFFER_SIZE & (UART_TX_BUFFER_SIZE - 1)) == 0),
    "UART_BUFFER_SIZE must be a power of 2"
);

#ifdef INTERRUPT_UART_CEN
#ifndef INTERRUPT_UART_H
#define INTERRUPT_UART_H

#include <stdint.h>
#include "../../config.h"
#include "assert.h"
#include <stdbool.h>

#define UART_RX_BUFFER_MASK (UART_RX_BUFFER_SIZE - 1)
#define UART_TX_BUFFER_MASK (UART_TX_BUFFER_SIZE - 1)

void int_uart_init(uint32_t baud);
uint16_t int_uart_write(const uint8_t *data, uint16_t len);
void int_uart_write_blocking(const uint8_t *data, uint16_t len);
void int_uart_print(const char *s);
uint8_t int_uart_read(uint8_t *data);
bool int_uart_available(void);

#endif
#endif
