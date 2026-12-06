/* SF3 retail BIN/MENU.OVL +0x6DA0 (MenuFunction_06DA0, 92 bytes) and +0x6DFC (iMenuMoveCursor, 772 bytes):
 * one 864-byte .text, exactly the retail allocation 0x6DA0-0x7100. */
#include "sf2/recovered.h"

/* MenuFunction_06DA0: MENU counterpart of MENU2 MenuFunction_06990 (src/recovered/menu2_function_06990.c):
 * reads the second byte of the menu-table pair for the current index, runs the two clean-up callees
 * and passes the byte on with (1, 1). */
void MenuFunction_06DA0(void)
{
    typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
    extern uint8_t menuIndex_8014F980;
    extern MenuPair menuTable_8014FE08[];
    extern void MenuCallee_8014EBEC(void);
    extern void MenuCallee_8002D364(void);
    extern void MenuCallee_8002ACBC(int32_t value, int32_t a, int32_t b);
    int32_t value = menuTable_8014FE08[menuIndex_8014F980 - 1].second;
    MenuCallee_8014EBEC();
    MenuCallee_8002D364();
    MenuCallee_8002ACBC(value, 1, 1);
}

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
    *(uint32_t *)(base + 0x6c20) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c30) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c28) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + 0x6c38) = (x2 & 0xffff) | (y2 << 16);
}
