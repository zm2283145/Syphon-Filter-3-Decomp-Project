#include "sf3/recovered.h"

extern uint16_t sf3_move_request_counts[2];
extern uint32_t sf3_game_init_word[];

void SYSGameInit(void)
{
    sf3_move_request_counts[0] = 0;
    sf3_move_request_counts[1] = 0;
    __asm__ volatile ("" : : : "memory");
    sf3_game_init_word[0] = 0;
    __asm__ volatile ("" : : : "memory");
}
