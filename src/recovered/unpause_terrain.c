#include "sf3/recovered.h"

extern uint8_t sf3_terrain_stream_pause;
extern uint8_t sf3_cd_error[];

void UnpauseTerrainStream(void)
{
    sf3_terrain_stream_pause = 0;
    __asm__ volatile ("" : : : "memory");
    sf3_cd_error[0] = 0;
    __asm__ volatile ("" : : : "memory");
}
