#include "sf3/script.h"

void ssNpcMoveNormal(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);

    *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 0x16u) = 20;
    **(uint32_t **)(uintptr_t)(gobj + 0x1cu) &= 0xc77cffff;
}
