#include "sf3/script.h"

/* SF3-only script command (model byte +9 = value + 128); name is a guess. */
void ssNpcSetBrightness(int16_t index, uint8_t value)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ_FIELD(index, 8u) + 9u) = value + 128;
}

