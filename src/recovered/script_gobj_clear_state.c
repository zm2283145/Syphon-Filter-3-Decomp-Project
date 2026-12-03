#include "sf3/script.h"

void ssGobjClearState(int16_t index, uint32_t state)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) &= ~(1 << state);
}
