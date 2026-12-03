#include "sf3/script.h"

/* SF3-only script action; name is a guess. */
void ssGobjSetCollisionValue(uint32_t index, int32_t value)
{
    SfAddress gobj = SS_GOBJ(index);

    *(int16_t *)(gameObjectsInfo + (uint16_t)index * 76 + 0x28) = value;
    *(int32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0xcu) + 0x140u) = value;
}
