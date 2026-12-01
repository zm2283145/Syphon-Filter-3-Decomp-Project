#include "sf3/recovered.h"

void EGSDisplayBuildLineG(uint8_t *packet, uint32_t color0, uint32_t xy0,
                          uint32_t color1, uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x04000000;
    *(uint32_t *)packet = 0;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last __asm__("$3") = *(volatile uint32_t *)&xy1;
        *(uint32_t *)(packet + 12) = color0 | 0x50000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 24) = color1;
        *(uint32_t *)(packet + 20) = last;
    }
}
