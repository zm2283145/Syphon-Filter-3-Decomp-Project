#include "sf3/recovered.h"

void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0,
                          uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x03000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x40000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 20) = xy1;
}

void EGSDisplayBuildTile1(uint8_t *packet, uint32_t color, uint32_t xy)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x02000000;
    *(uint32_t *)packet = 0;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x68000000;
    *(uint32_t *)(packet + 16) = xy;
}
