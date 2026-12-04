/* SF3 retail BIN/INIT.OVL +0xD74C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla.c (MIT). */
#include "sf2/recovered.h"

void InterfaceHealthMeterTexture(uint8_t *texture)
{
    typedef struct {
        uint8_t unknown_000[20];
        int16_t clut[256];
        int16_t rect[4];
    } SfInterfaceMeterView;
    extern SfInterfaceMeterView gInterface;
    extern void *memcpy(void *dest, const void *source, unsigned int size);
    int16_t *clut;
    int32_t i;
    gInterface.rect[0] = *(int16_t *)(texture + 28);
    gInterface.rect[1] = *(int16_t *)(texture + 30);
    gInterface.rect[2] = *(int16_t *)(texture + 32);
    gInterface.rect[3] = *(int16_t *)(texture + 34);
    memcpy(gInterface.clut, *(const void **)(texture + 36), gInterface.rect[2] * 2);
    clut = gInterface.clut;
    for (i = 0; i < 256; i++, clut++) {
        if (*clut & 0x7FFF) {
            *clut |= 0x8000;
        }
    }
}
