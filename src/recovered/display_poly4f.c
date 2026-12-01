#include "sf3/recovered.h"

void EGSDisplayBuildPoly4F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3)
{
    *(uint32_t *)(packet + 8) = 0x05000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x28000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 20) = xy1;
    {
        register uint32_t third __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth __asm__("$5") = *(volatile uint32_t *)&xy3;
        *(volatile uint16_t *)(packet + 6) = 4;
        *(uint32_t *)(packet + 24) = third;
        *(uint32_t *)(packet + 28) = fourth;
    }
}
