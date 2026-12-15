#include "sf3/recovered.h"

extern uint16_t gMoveRequestCount;
extern uint16_t gPrevMoveRequestCount;
extern uint32_t sf3_game_init_word[];

void SYSGameInit(void)
{
    gMoveRequestCount = 0;
    gPrevMoveRequestCount = 0;
    __asm__ volatile ("" : : : "memory");
    sf3_game_init_word[0] = 0;
    __asm__ volatile ("" : : : "memory");
}
