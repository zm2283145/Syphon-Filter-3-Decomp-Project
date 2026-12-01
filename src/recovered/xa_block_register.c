#include "sf3/recovered.h"

int32_t snd_RegisterXABlockWithLoc(uint8_t *state, SfAddress block)
{
    int32_t result;
    *(SfAddress *)(state + 0x84) = block;
    __asm__ volatile ("" : : : "memory");
    result = -7;
    if (block) {
        result = 0;
    }
    return result;
}
