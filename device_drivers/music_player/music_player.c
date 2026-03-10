#include "music_player.h"
#include "music_player_commands.h" /* include here to not pollute the name space */
#include <stdint.h>

void music_player_pause(void) {
	PLAYER_TX_CMD_START;
	blocking_uart_tx(PLAYER_PAUSE);
	blocking_uart_tx(PLAYER_NO_FEEDBACK);
	blocking_uart_tx(0x00);
	blocking_uart_tx(0x00);
	blocking_uart_tx(PLAYER_PAUSE_CHECKSUM_HI);
	blocking_uart_tx(PLAYER_PAUSE_CHECKSUM_LO);
	blocking_uart_tx(PLAYER_CMD_END);
}

void music_player_play(void) {
	PLAYER_TX_CMD_START;
	blocking_uart_tx(PLAYER_PLAY);
	blocking_uart_tx(PLAYER_NO_FEEDBACK);
	blocking_uart_tx(0x00);
	blocking_uart_tx(0x00);
	blocking_uart_tx(PLAYER_PLAY_CHECKSUM_HI);
	blocking_uart_tx(PLAYER_PLAY_CHECKSUM_LO);
	blocking_uart_tx(PLAYER_CMD_END);
}

void music_player_next(void) {
	PLAYER_TX_CMD_START;
	blocking_uart_tx(PLAYER_NEXT);
	blocking_uart_tx(PLAYER_NO_FEEDBACK);
	blocking_uart_tx(0x00);
	blocking_uart_tx(0x00);
	blocking_uart_tx(PLAYER_NEXT_CHECKSUM_HI);
	blocking_uart_tx(PLAYER_NEXT_CHECKSUM_LO);
	blocking_uart_tx(PLAYER_CMD_END);
}


void music_player_reset(void) {
	PLAYER_TX_CMD_START;
	blocking_uart_tx(PLAYER_RESET);
	blocking_uart_tx(PLAYER_NO_FEEDBACK);
	blocking_uart_tx(0x00);
	blocking_uart_tx(0x00);
	blocking_uart_tx(PLAYER_RESET_CHECKSUM_HI);
	blocking_uart_tx(PLAYER_RESET_CHECKSUM_LO);
	blocking_uart_tx(PLAYER_CMD_END);
}

/*	###	###	###	*/
static inline void player_checksum_calc(uint8_t cmd, uint16_t arg, uint16_t* checksum) {
	uint8_t hi = (arg >> 8) & 0xFF; 
	uint8_t lo = arg & 0xFF; 
	*checksum = 0 - (0xFF + 0x06 + cmd + 0x00 + hi + lo);
}

void music_player_volume_set(uint8_t vol) {
	uint16_t checksum = 0;
	player_checksum_calc(PLAYER_VOLUME_SET, (uint16_t) vol, &checksum);

	PLAYER_TX_CMD_START;
	blocking_uart_tx(PLAYER_VOLUME_SET);
	blocking_uart_tx(PLAYER_NO_FEEDBACK);
	blocking_uart_tx(0x00);
	blocking_uart_tx(vol);
	blocking_uart_tx((uint8_t)(checksum >> 8));
	blocking_uart_tx((uint8_t)(checksum & 0xFF));
	blocking_uart_tx(PLAYER_CMD_END);
}

void music_player_eq_set(uint8_t eq_type) {
    if (eq_type > 5) eq_type = 0; 

    uint16_t checksum = 0;
    player_checksum_calc(PLAYER_EQ_SET, (uint16_t)eq_type, &checksum);

    PLAYER_TX_CMD_START;
    blocking_uart_tx(PLAYER_EQ_SET);
    blocking_uart_tx(PLAYER_NO_FEEDBACK);
    blocking_uart_tx(0x00);
    blocking_uart_tx(eq_type);
    blocking_uart_tx((uint8_t)(checksum >> 8));
    blocking_uart_tx((uint8_t)(checksum & 0xFF));
    blocking_uart_tx(PLAYER_CMD_END);
}

void music_player_set_sd() {
    PLAYER_TX_CMD_START;
    blocking_uart_tx(PLAYER_SELECT_SD);
    blocking_uart_tx(PLAYER_NO_FEEDBACK);
    blocking_uart_tx(0x00);
    blocking_uart_tx(PLAYER_SELECT_SD_ARG);
    blocking_uart_tx(PLAYER_SELECT_SD_CHECKSUM_HI);
    blocking_uart_tx(PLAYER_SELECT_SD_CHECKSUM_LO);
    blocking_uart_tx(PLAYER_CMD_END);
}
