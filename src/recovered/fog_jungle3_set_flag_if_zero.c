#include "sf3/recovered.h"

extern uint8_t sf3_fog_jungle3_flag;

void SF3FOG_Jungle3SetFlagIfZero(const uint8_t *input)
{
    const uint8_t *referenced = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(input + 28);

    if (referenced[18] == 0)
        sf3_fog_jungle3_flag = 1;
}
