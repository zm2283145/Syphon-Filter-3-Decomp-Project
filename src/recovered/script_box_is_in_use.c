#include "sf3/script.h"

uint32_t ssBoxIsInUse(uint16_t box)
{
    return iBitArrayTest(box, *(uint32_t **)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfo + 0x20u) + 0x578u));
}
