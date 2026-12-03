#include "sf3/script.h"

uint32_t ssNpcIsIncapacitated(int16_t index)
{
    return SS_GOBJ_HITPOINTS(index) == -2;
}
