#include "sf3/recovered.h"

void EndFlash(uint8_t *display)
{
    SfAddress flash = *(SfAddress *)(display + 0x1c);
    *(uint32_t *)(uintptr_t)flash = 0;
    display[0x0a] &= (uint8_t)~0x10;
}
