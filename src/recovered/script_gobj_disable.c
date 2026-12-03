#include "sf3/script.h"

void ssGobjDisable(uint32_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) |= 2;
    SysPostMessage(17, 4, (uint16_t)index, (uint16_t)index, 0, 0, 0, 0);
}
