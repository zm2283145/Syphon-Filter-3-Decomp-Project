#include "sf3/script.h"

void ssNpcSetHeadAimingTarget(int16_t index, int16_t target)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->head_aiming = 1;
    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->head_aiming_target_10 = target;
}
