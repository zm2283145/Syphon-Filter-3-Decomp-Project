#include "sf3/script.h"

uint32_t ssNpcTargetIsLOS(int16_t index)
{
    return (*(uint32_t *)(uintptr_t)SS_GOBJ_FIELD(index, 0x14u) >> 17) & 1;
}
