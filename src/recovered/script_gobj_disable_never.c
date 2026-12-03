#include "sf3/script.h"

void ssGobjSetDisableNever(int16_t index, uint32_t never)
{
    uint8_t *flags = (uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u);

    if (never) {
        *flags |= 1;
    } else {
        *flags &= ~1;
    }
}
