#include "sf3/recovered.h"

uint32_t EndFlash(uint8_t *display)
{
    uint32_t result;
    *(uint32_t *)(uintptr_t)*(SfAddress *)(display + 0x1c) = 0;
    result = display[0x0a] & 0xef;
    display[0x0a] = (uint8_t)result;
    return result;
}
