/* SF3 retail BIN/INIT.OVL +0xFB1C: ShadowLoadTexture. Ported from the SF2 recovered
 * src/recovered/overlay_init_round10.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void ShadowLoadTexture(void)
{
    extern uint8_t shadowTexture_8016FAB8;
    extern void InitCallee_800F42AC(const int16_t *rect, const void *texture);
    int16_t rect[4];
    rect[0] = 0x3E0;
    rect[1] = 0x120;
    rect[2] = 0x10;
    rect[3] = 0x20;
    InitCallee_800F42AC(rect, &shadowTexture_8016FAB8);
}
