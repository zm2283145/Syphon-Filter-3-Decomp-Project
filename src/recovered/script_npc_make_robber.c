#include "sf3/script.h"

void ssNpcMakeRobber(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->cop = 0;
    **(int16_t **)(uintptr_t)(gobj + 0x14u) = -1;
}
