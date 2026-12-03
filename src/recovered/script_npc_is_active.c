#include "sf3/script.h"

uint32_t ssNpcIsActive(int16_t index)
{
    return *(uint32_t *)(uintptr_t)SS_GOBJ_FIELD(index, 8u) != 0;
}
