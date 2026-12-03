#include "sf3/script.h"

void ssNpcSetHitpoints(int16_t index, uint32_t hitpoints)
{
    SS_GOBJ_HITPOINTS(index) = hitpoints;
}
