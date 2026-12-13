/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU2.OVL +0x35E0: iLeaveCentering (288 bytes; the 288-byte .text is exactly the retail allocation). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iLeaveCentering, SF2 637040a). SF3 menu poly/fade area at MenuGlobal+0x1E290 (SF2 +0x1D538; the known +0xD58 shift). MENU2 has five centering strings (MENU: six). Renamed SF2-address labels: D_8014B1D8->D_8014F758, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666. */
/* iLeaveCentering: Leaves the screen-centering menu: deletes the centering poly from the text camera, resets the six centering strings' intensities (the last one highlighted), shifts POSITION by the change between the old and new screen offset, stores the new offset and clears bit 0 of MenuGlobal_80123666. */
void iLeaveCentering(void)
{
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t D_8014F758[];
    extern uint16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80123666;
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint32_t i;
    EGSDisplayDeletePoly(gTextCamera, MenuGlobal_80117688 + (0x1E290 + SF3_PAL_MENU_DELTA_B));
    for (i = 0; i < 5; i++) {
        if (i == 4)
            TextSetStringIntensity(D_8014F758[i], 180, 180, 240);
        else
            TextSetStringIntensity(D_8014F758[i], 110, 130, 200);
    }
    POSITION[0] -= gScreenOffset[0] - mCurItem[0];
    POSITION[1] -= gScreenOffset[1] - mCurItem[1];
    gScreenOffset[0] = mCurItem[0];
    gScreenOffset[1] = mCurItem[1];
    MenuGlobal_80123666 &= 0xfffe;
}
