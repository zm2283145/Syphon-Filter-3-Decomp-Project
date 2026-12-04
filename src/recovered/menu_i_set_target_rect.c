/* SF3 retail BIN/MENU.OVL +0x1058. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb4.c (MIT). */
#include "sf2/recovered.h"

void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h)
{
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    int32_t dx, dy, dw, dh;
    *(int32_t *)&mSelectionRect.target[0] = ((x << 6) & 0xffff) | (y << 22);
    *(int32_t *)&mSelectionRect.target[2] = ((w << 6) & 0xffff) | (h << 22);
    dx = mSelectionRect.target[0] - mSelectionRect.current[0];
    dy = mSelectionRect.target[1] - mSelectionRect.current[1];
    dw = mSelectionRect.target[2] - mSelectionRect.current[2];
    dh = mSelectionRect.target[3] - mSelectionRect.current[3];
    mSelectionRect.step[0] = dx / 4;
    mSelectionRect.step[1] = dy / 4;
    mSelectionRect.step[2] = dw / 4;
    mSelectionRect.step[3] = dh / 4;
}
