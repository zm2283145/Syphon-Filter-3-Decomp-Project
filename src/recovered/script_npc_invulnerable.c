#include "sf3/script.h"

void ssNpcInvulnerable(int16_t index)
{
    int16_t *hitpoints = &SS_GOBJ_HITPOINTS(index);

    if (*hitpoints > 0) {
        *hitpoints = 0x7fff;
    }
}
