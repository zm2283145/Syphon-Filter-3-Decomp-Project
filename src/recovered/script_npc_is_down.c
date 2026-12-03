#include "sf3/script.h"

uint32_t ssNpcIsDown(int16_t index)
{
    int16_t hitpoints = SS_GOBJ_HITPOINTS(index);

    return hitpoints <= 0 || hitpoints == -2;
}
