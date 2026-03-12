#include "config.h"
#include "drivers/ring_buffer/ring_buffer.h"
#include <stdint.h>

volatile ring_buffer_t uart_rx;
volatile ring_buffer_t uart_tx;

void main(void) {
    /*  Initialize uart buffer for async uart recive and transmit
     *
     */
    uint8_t uart_rx_buf[UART_RX_BUFFER_SIZE] = {0};
    rb_init(&uart_rx, &uart_rx_buf[0], UART_TX_BUFFER_SIZE);

    uint8_t uart_tx_buf[UART_TX_BUFFER_SIZE] = {0};
    rb_init(&uart_tx, &uart_tx_buf[0], UART_TX_BUFFER_SIZE);
}
