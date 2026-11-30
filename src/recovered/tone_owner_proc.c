#include "sf3/recovered.h"

void snd_ToneOwnerProc(uint32_t tone, uint8_t *owner, int32_t event)
{
    if (event < 5) {
        if (event > 0)
            *(uint32_t *)(owner + 0x1c) &= ~(1u << tone);
    }
}
