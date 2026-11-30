#include "sf3/recovered.h"

void npcForcePath(uint8_t *npc, uint8_t path)
{
    SfAddress state = *(SfAddress *)(npc + 0x1c);
    uint32_t flags = *(uint32_t *)(uintptr_t)state | 0x08800000u;
    *(uint32_t *)(uintptr_t)state = flags & 0xcffcffffu;
    if (flags & 0x100u)
        *(uint32_t *)(uintptr_t)(state + 4) |= 0x2000u;
    *(uint8_t *)(uintptr_t)(state + 0x15) = path;
}
