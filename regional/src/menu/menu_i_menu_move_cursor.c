/* PAL member of src/recovered/menu_i_menu_move_cursor.c; original US notes below. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuMoveCursor, SF2 637040a). Cursor POLY_G4 xy words at MenuGlobal+0x6C20.. (SF2 +0x5F48..). Renamed SF2-address labels: D_8014B1C0->D_8014FC50, D_8014B1C8->D_8014FC58, MenuGlobal_80114920->MenuGlobal_80117688. */
/* iMenuMoveCursor: Eases the four menu selection-cursor rectangle components (x, y, w, h in 10.6 fixed point at D_8014FC50) toward mSelectionRect: while the distance exceeds half the per-component step it adds the step, otherwise it snaps to the target and clears the step. Then writes the rectangle as the four xy words of the cursor POLY_G4 at MenuGlobal_80117688+0x5F40. */
void iMenuMoveCursor(void)
{
    #define ABS(x) ((x) < 0 ? -(x) : (x))
    #define MOVE_CURSOR(i)                                          \
        if (ABS(D_8014FC58[i] / 2) < ABS(mSelectionRect[i] - D_8014FC50[i])) \
            D_8014FC50[i] += D_8014FC58[i];                                       \
        else {                                                      \
            D_8014FC58[i] = 0;                                             \
            D_8014FC50[i] = mSelectionRect[i];                             \
        }
    extern int16_t mSelectionRect[];
    extern int16_t D_8014FC50[];
    extern int16_t D_8014FC58[];
    extern uint8_t *MenuGlobal_80117688;
    int32_t half;
    int32_t x, y, x2, y2;
    uint8_t *base;

    MOVE_CURSOR(0)
    MOVE_CURSOR(1)
    MOVE_CURSOR(2)
    MOVE_CURSOR(3)
    x = D_8014FC50[0] >> 6;
    y = D_8014FC50[1] >> 6;
    x2 = x + (D_8014FC50[2] >> 6);
    y2 = y + (D_8014FC50[3] >> 6);
    base = MenuGlobal_80117688;
    *(uint32_t *)(base + (0x6c20 + SF3_PAL_MENU_DELTA_B)) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + (0x6c30 + SF3_PAL_MENU_DELTA_B)) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + (0x6c28 + SF3_PAL_MENU_DELTA_B)) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + (0x6c38 + SF3_PAL_MENU_DELTA_B)) = (x2 & 0xffff) | (y2 << 16);
}
