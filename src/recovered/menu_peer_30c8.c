#include "sf3/recovered.h"

extern SfAddress menuHeap_30C8;
extern void MenuCallee_30C8(void *slot);

void MenuFunction_030C8(void)
{
    uint8_t *slot = (uint8_t *)(uintptr_t)(menuHeap_30C8 + 0x6C74);
    int32_t index;
    for (index = 0; index < 3; ++index, slot += 0x70)
        MenuCallee_30C8(slot);
}
