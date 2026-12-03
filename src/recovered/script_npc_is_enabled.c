#include "sf3/script.h"

uint32_t ssNpcIsEnabled(int16_t index)
{
    return ((*(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) >> 1) ^ 1) & 1;
}
