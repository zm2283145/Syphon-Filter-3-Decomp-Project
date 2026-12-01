#include "sf3/recovered.h"

void EGSDisplayBuildPoly4G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3,
                           uint32_t color1, uint32_t color2, uint32_t color3)
{
    *(uint32_t *)(packet + 8) = 0x08000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color0 | 0x38000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 24) = xy1;
    {
        register uint32_t third_xy __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth_xy __asm__("$5") = *(volatile uint32_t *)&xy3;
        register uint32_t second_color __asm__("$6") =
            *(volatile uint32_t *)&color1;
        register uint32_t third_color __asm__("$7") =
            *(volatile uint32_t *)&color2;
        register uint32_t fourth_color __asm__("$8") =
            *(volatile uint32_t *)&color3;
        *(volatile uint16_t *)(packet + 6) = 4;
        *(uint32_t *)(packet + 32) = third_xy;
        *(uint32_t *)(packet + 40) = fourth_xy;
        *(uint32_t *)(packet + 20) = second_color;
        *(uint32_t *)(packet + 28) = third_color;
        *(uint32_t *)(packet + 36) = fourth_color;
    }
}
