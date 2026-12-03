#include "sf3/recovered.h"

void iUseObjectReactivateMessage(SfAddress object, uint32_t value, int32_t index)
{
    uint32_t *bits = *(uint32_t **)(uintptr_t)(*(SfAddress *)(uintptr_t)(object + 0x20u) + 0x578u);
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    if (bits[word] & mask) {
        SysPostMessage(16, 3, *(int16_t *)(uintptr_t)(object + 2u), value,
                       *(int16_t *)(uintptr_t)(object + 2u), 0, 0, 0);
    }
}
