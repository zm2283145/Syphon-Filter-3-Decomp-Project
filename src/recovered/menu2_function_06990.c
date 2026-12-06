#include "sf3/recovered.h"

// SYM menuIndex_8014F47C=0x8014F47C
// SYM menuTable_8014F8F8=0x8014F8F8
// SYM MenuCallee_8014E74C=0x8014E74C
// SYM MenuCallee_8002D364=0x8002D364
// SYM MenuCallee_8002ACBC=0x8002ACBC
extern uint8_t menuIndex_8014F47C;
typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
extern MenuPair menuTable_8014F8F8[];
extern void MenuCallee_8014E74C(void);
extern void MenuCallee_8002D364(void);
extern void MenuCallee_8002ACBC(int32_t value, int32_t a, int32_t b);

void MenuFunction_06990(void)
{
    int32_t value = menuTable_8014F8F8[menuIndex_8014F47C - 1].second;
    MenuCallee_8014E74C();
    MenuCallee_8002D364();
    MenuCallee_8002ACBC(value, 1, 1);
}

/* iMenuMoveCursor (MENU2 +0x69EC, 772 bytes) is grouped with MenuFunction_06990 (92 bytes): the 864-byte .text is exactly the retail allocation 0x6990-0x6CF0. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuMoveCursor, SF2 637040a). Cursor POLY_G4 xy words at MenuGlobal+0x6C20.. (SF2 +0x5F48..). Renamed SF2-address labels: D_8014B1C0->D_8014F740, D_8014B1C8->D_8014F748, MenuGlobal_80114920->MenuGlobal_80117688. */
/* iMenuMoveCursor: Eases the four menu selection-cursor rectangle components (x, y, w, h in 10.6 fixed point at D_8014F740) toward mSelectionRect: while the distance exceeds half the per-component step it adds the step, otherwise it snaps to the target and clears the step. Then writes the rectangle as the four xy words of the cursor POLY_G4 at MenuGlobal_80117688+0x5F40. */
void iMenuMoveCursor(void)
{
    #define ABS(x) ((x) < 0 ? -(x) : (x))
    #define MOVE_CURSOR(i)                                          \
        if (ABS(D_8014F748[i] / 2) < ABS(mSelectionRect[i] - D_8014F740[i])) \
            D_8014F740[i] += D_8014F748[i];                                       \
        else {                                                      \
            D_8014F748[i] = 0;                                             \
            D_8014F740[i] = mSelectionRect[i];                             \
        }
    extern int16_t mSelectionRect[];
    extern int16_t D_8014F740[];
    extern int16_t D_8014F748[];
    extern uint8_t *MenuGlobal_80117688;
    int32_t half;
    int32_t x, y, x2, y2;
    uint8_t *base;

    MOVE_CURSOR(0)
    MOVE_CURSOR(1)
    MOVE_CURSOR(2)
    MOVE_CURSOR(3)
    x = D_8014F740[0] >> 6;
    y = D_8014F740[1] >> 6;
    x2 = x + (D_8014F740[2] >> 6);
    y2 = y + (D_8014F740[3] >> 6);
    base = MenuGlobal_80117688;
    *(uint32_t *)(base + 0x6c20) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c30) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x6c28) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + 0x6c38) = (x2 & 0xffff) | (y2 << 16);
}
