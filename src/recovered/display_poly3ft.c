#include "sf3/recovered.h"

void EGSDisplayBuildPoly3FT(uint8_t *packet, uint32_t color, uint32_t xy0,
                            uint32_t uv0, uint32_t xy1, uint32_t uv1,
                            uint32_t xy2, uint32_t uv2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x07000000;
    *(uint32_t *)packet = 0;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t middle_xy __asm__("$3") =
            *(volatile uint32_t *)&xy1;
        register uint32_t middle_uv __asm__("$8") =
            *(volatile uint32_t *)&uv1;
        register uint32_t last_xy __asm__("$9") =
            *(volatile uint32_t *)&xy2;
        register uint32_t last_uv __asm__("$10") =
            *(volatile uint32_t *)&uv2;
        *(uint32_t *)(packet + 12) = color | 0x24000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = uv0;
        *(uint32_t *)(packet + 24) = middle_xy;
        *(uint32_t *)(packet + 28) = middle_uv;
        *(uint32_t *)(packet + 32) = last_xy;
        *(uint32_t *)(packet + 36) = last_uv;
    }
}
