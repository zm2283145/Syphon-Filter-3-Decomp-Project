#include "sf3/script.h"

uint32_t ssModelIsLoaded(int16_t index)
{
    SfAddress model = *(SfAddress *)(uintptr_t)(SS_GOBJ_FIELD(index, 8u) + 0x10u);

    return ((*(uint32_t *)(uintptr_t)(model + 0x28u) >> 23) ^ 1) & 1;
}
