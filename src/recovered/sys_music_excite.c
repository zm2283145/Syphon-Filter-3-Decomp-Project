#include "sf3/recovered.h"

void SysSetMusicExciteLevel(uint8_t value)
{
    snd_SetGlobalExcite(value);
}

void SysUpdateMusicExciteLevel(int32_t target)
{
    int32_t current = snd_GetGlobalExcite();
    if (target < current)
        current = (int32_t)((uint32_t)current - 5u);
    if (current < target)
        current = target;
    snd_SetGlobalExcite((uint8_t)current);
}
