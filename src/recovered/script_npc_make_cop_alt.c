#include "sf3/script.h"

/* SF3-only variant of ssNpcMakeCop that sets the +0xc bit 14; name is a guess. */
void ssNpcMakeCopAlerted(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->cop = 1;
    *(uint32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 0xcu) |= 0x4000u;
    **(int16_t **)(uintptr_t)(gobj + 0x14u) = -1;
}
