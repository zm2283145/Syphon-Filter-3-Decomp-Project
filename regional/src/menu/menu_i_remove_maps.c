/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU.OVL +0x34BC: iRemoveMaps (444 bytes). The assembler pads its .text to 448 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iRemoveMaps: SF3 port of SF2 src/recovered/overlay_sweep_round6.c (sf_func_80145268, SF2 MENU +0x3118, 444 bytes): waits for streaming if the map is still loading, deletes the two map sprites, the player marker and frame polygons and the quads of the eleven map markers, resets the six main-menu string intensities, clears the target rectangle and restores the plasma palette. The map markers are modelled as an array of 64-byte records (two 32-byte quads) in the menu work area; SF3 moves the block by +0xCD8 and has 11 markers. Testing the marker through (base->pq + i)->active and deleting &base->pq[i] reproduces retail's two address forms without any computed byte offsets. */
void iRemoveMaps(void)
{
    struct MenuSpr { uint8_t d[0x28]; int32_t active; };
    struct MenuPq { int32_t active; uint8_t d[0x1C]; uint8_t poly2[0x20]; }; /* one map marker: two 32-byte quads */
    struct MenuBlk {
        uint8_t p0[(0x6C40 + SF3_PAL_MENU_DELTA_A)];
        uint8_t polyA[0x18];
        uint8_t polyB[(0x1DC74 + SF3_PAL_MENU_DELTA_B) - (0x6C58 + SF3_PAL_MENU_DELTA_A)];
        struct MenuSpr spr[2];
        uint8_t p1[(0x1DF8C + SF3_PAL_MENU_DELTA_B) - (0x1DCCC + SF3_PAL_MENU_DELTA_B)];
        int32_t polyC[8];
        int32_t polyD[8];
        struct MenuPq pq[11];
    };
    extern int32_t D_8014FC68[];
    extern struct MenuBlk *MenuGlobal_80117688;
    extern int32_t MenuGlobal_8014F6C4;
    extern uint8_t D_80146978[];
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iSetTargetRect(int32_t, int32_t, int32_t, int32_t);
    extern void PlasmaInitPalette(int32_t, void *);
    struct MenuBlk *base;
    SfAddress cam;
    int32_t i;
    uint32_t j;

    base = MenuGlobal_80117688;
    cam = gTextCamera;
    if (!(MenuGlobal_8014F6C4 & 0x80)) {
        StreamSynchronous();
    }
    for (i = 0; i < 2; i++) {
        if (base->spr[i].active != 0) {
            EGSDisplayDeleteSprite((uint8_t *)cam, (uint8_t *)&base->spr[i]);
        }
    }
    if (base->polyC[0] != 0) {
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyC);
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyD);
        EGSDisplayDeletePoly(cam, base->polyA);
        EGSDisplayDeletePoly(cam, base->polyB);
    }
    for (i = 0; i < 11; i++) {
        if ((base->pq + i)->active != 0) {
            EGSDisplayDeletePoly(cam, (uint8_t *)&base->pq[i]);
            EGSDisplayDeletePoly(cam, base->pq[i].poly2);
        }
    }
    for (j = 0; j < 6; j++) {
        TextSetStringIntensity(D_8014FC68[j], 0x6E, 0x82, 0xC8);
    }
    iSetTargetRect(0, 0, 0, 0);
    PlasmaInitPalette(4, D_80146978);
}
