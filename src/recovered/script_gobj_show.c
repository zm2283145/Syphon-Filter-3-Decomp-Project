#include "sf3/script.h"

void ssGobjShow(int16_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) &= ~2;
}
