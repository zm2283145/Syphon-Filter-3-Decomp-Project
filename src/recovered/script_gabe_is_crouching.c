#include "sf3/script.h"

uint32_t ssGabeIsCrouching(uint32_t first, uint32_t second)
{
    return iBitArrayTest(20, *(uint32_t **)(uintptr_t)(gPlayerInfo + 0x10u));
}
