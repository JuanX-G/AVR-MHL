#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "../../config.h"

void blocking_uart_init(uint16_t ubrr);
void blocking_uart_tx(uint8_t data);
uint8_t blocking_uart_rx(void);
void blocking_uart_print(const char *str);

#endif
