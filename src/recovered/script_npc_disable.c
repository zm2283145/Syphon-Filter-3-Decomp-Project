#include "sf3/script.h"

void NPCDeactivateImmediate(uint16_t index);

void ssNpcDisable(uint32_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) |= 2;
    NPCDeactivateImmediate(index);
}
