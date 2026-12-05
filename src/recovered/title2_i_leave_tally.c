#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x7F44: iLeaveTally, 296 bytes. Ported from SF2
 * src/recovered/title_overlay_ovla_d.c; SF3 shrinks the first sprite list to 10 at mData+0x1C4F0, the per-player
 * lists to 27 at mData+0x1C6A8 and moves the tally word to mData+0x17CE8 (all visible in the target). */
void iLeaveTally(void)
{
    typedef struct { uint8_t unknown_00[20]; uint8_t r, g, b; uint8_t unknown_17[17]; int32_t handle; } SfTallySprite;
    extern uint8_t *mData;
    extern int32_t mMpArenasLoaded;
    extern int32_t mMpPlayersLoaded;
    SfTallySprite *sprite;
    int32_t i;
    int32_t j;
    uint32_t k;

    mMpArenasLoaded = 0;
    mMpPlayersLoaded = 0;
    sprite = (SfTallySprite *)(mData + 0x1C4F0);
    for (i = 0; i < 10; i++) {
        sprite[i].r = sprite[i].g = sprite[i].b = 0;
        if (sprite[i].handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[i]);
    }
    for (j = 0; j < 2; j++) {
        sprite = (SfTallySprite *)(mData + (j * 1232 + 0x1C6A8));
        for (k = 0; k < 27; k++) {
            sprite[k].r = sprite[k].g = sprite[k].b = 0;
            if (sprite[k].handle)
                EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[k]);
        }
    }
    FlushAllStreamRequests();
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x17CE8) = 4075;
}
