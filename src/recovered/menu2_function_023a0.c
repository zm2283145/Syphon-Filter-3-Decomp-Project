/* SF3 MENU2 +0x23A0: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_02214) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014AF00->D_8014F484, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuGlobal_8014AC3C->MenuGlobal_8014F1E4, func_8014A67C->func_8014EC28. */
#include "sf2/recovered.h"

/* MenuFunction_023A0: Clears the menu item values from the given index down, removes the two menu text windows and redraws with the remaining count. */
void MenuFunction_023A0(int32_t n)
{
    struct MenuItem { int32_t a; int32_t b; int32_t *c; };
    struct MenuMode { struct MenuItem *items; int32_t pad[7]; };
    extern int32_t mMenuMode;
    extern struct MenuMode D_8014F484[];
    extern int32_t MenuGlobal_8014F1D8;
    extern int32_t MenuGlobal_8014F1E4;
    extern void func_8014EC28(int32_t);
    struct MenuItem *items = D_8014F484[mMenuMode].items;
    int32_t cnt;
    int32_t i;

    for (i = n; i >= 0; i--)
        if (*items[i].c != -1)
            break;
    cnt = i + 1;
    for (; i >= 0; i--)
        *items[i].c = -1;
    TextRemoveWindowNow(MenuGlobal_8014F1D8);
    TextRemoveWindowNow(MenuGlobal_8014F1E4);
    func_8014EC28(cnt);
}
