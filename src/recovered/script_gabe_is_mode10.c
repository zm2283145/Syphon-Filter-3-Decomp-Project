#include "sf3/script.h"

/* SF3-only script condition (player state byte == 10); name is a guess. */
uint32_t ssGabeIsActionMode10(void)
{
    return *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfo + 0x10u) + 0xcu) == 10;
}
