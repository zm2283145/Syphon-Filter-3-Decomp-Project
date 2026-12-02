#include "sf3/recovered.h"

extern uint32_t sf3_terrain_fog_word;

void EGSDisplaySetTerrainFog(uint32_t first, uint32_t second)
{
    sf3_terrain_fog_word = (second << 16) + (uint32_t)(int32_t)(int16_t)first;
}
