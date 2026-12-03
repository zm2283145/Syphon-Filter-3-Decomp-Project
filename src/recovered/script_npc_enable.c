#include "sf3/script.h"

void ssNpcEnable(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);
    int16_t hitpoints = *(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x18u) + 8u);

    if (hitpoints > 0 || hitpoints == -2) {
        *(uint8_t *)(uintptr_t)(gobj + 0x27u) &= ~2;
    }
}
