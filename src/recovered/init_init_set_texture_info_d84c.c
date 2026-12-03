/* SF3 retail BIN/INIT.OVL +0xD84C. Name is a guess: fills a 16-byte texture descriptor
 * (mode, texture page, U/V, size, CLUT) from a loaded TIM header view. */
#include "sf2/recovered.h"

extern uint8_t initTextureInfo_80132084[];

void InitSetTextureInfo_D84C(uint8_t *tim, int32_t slot)
{
    uint8_t *info = initTextureInfo_80132084 + slot * 16;
    int32_t mode = *(int32_t *)(tim + 12) & 3;
    uint32_t y = *(uint16_t *)(tim + 18);
    uint32_t x = *(uint16_t *)(tim + 16);
    int32_t shift;
    uint32_t tpage;
    *(int32_t *)info = mode << 24;
    tpage = (mode << 7) | ((y >> 4) & 0x10) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
    *(int16_t *)(info + 4) = tpage & 0x1F;
    shift = 2 - mode;
    info[6] = (*(int16_t *)(tim + 16) - ((tpage & 0xF) << 6)) << shift;
    info[7] = *(uint16_t *)(tim + 18);
    *(int16_t *)(info + 8) = *(uint16_t *)(tim + 20) << shift;
    *(int16_t *)(info + 10) = *(uint16_t *)(tim + 22);
    *(int16_t *)(info + 12) = *(uint16_t *)(tim + 28);
    *(int16_t *)(info + 14) = *(uint16_t *)(tim + 30);
}
