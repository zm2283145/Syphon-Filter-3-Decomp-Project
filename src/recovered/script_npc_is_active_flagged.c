#include "sf3/script.h"

/* SF3-only script condition; name is a guess. */
uint8_t ssNpcIsActive(uint16_t index);

uint32_t ssNpcIsActiveAndFlagged(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);
    uint32_t result = 0;

    if (ssNpcIsActive(index)) {
        if (*(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 8u) + 8u) & 0x40) result = 1;
    }
    return result;
}



