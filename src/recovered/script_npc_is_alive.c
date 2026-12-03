#include "sf3/script.h"

uint32_t ssNpcIsAlive(int16_t index)
{
    return SS_GOBJ_HITPOINTS(index) > 0;
}
