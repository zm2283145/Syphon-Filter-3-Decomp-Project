#include "sf3/script.h"

void ssNpcThrowGrenade(int16_t index, uint32_t target)
{
    SfAddress gobj = SS_GOBJ(index);
    uint32_t *ai = *(uint32_t **)(uintptr_t)(gobj + 0x1cu);

    if (!(ai[0] & 0x100)) {
        ai[1] |= 0x800;
        *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 0x14u) = target;
    }
}
