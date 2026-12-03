#include "sf3/script.h"

void ssNpcSetAggression(int16_t index, uint32_t aggression)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ_FIELD(index, 0x1cu) + 0x13u) = aggression;
}
