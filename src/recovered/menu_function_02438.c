/* SF3 MENU +0x2438: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_02214) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014AF00->D_8014F988, MenuGlobal_8014AC30->MenuGlobal_8014F6B0, MenuGlobal_8014AC3C->MenuGlobal_8014F6BC, func_8014A67C->func_8014F0C8. */
#include "sf2/recovered.h"

/* MenuFunction_02438: Clears the menu item values from the given index down, removes the two menu text windows and redraws with the remaining count. */
void MenuFunction_02438(int32_t n)
{
    struct MenuItem { int32_t a; int32_t b; int32_t *c; };
    struct MenuMode { struct MenuItem *items; int32_t pad[7]; };
    extern int32_t mMenuMode;
    extern struct MenuMode D_8014F988[];
    extern int32_t MenuGlobal_8014F6B0;
    extern int32_t MenuGlobal_8014F6BC;
    extern void func_8014F0C8(int32_t);
    struct MenuItem *items = D_8014F988[mMenuMode].items;
    int32_t cnt;
    int32_t i;

    for (i = n; i >= 0; i--)
        if (*items[i].c != -1)
            break;
    cnt = i + 1;
    for (; i >= 0; i--)
        *items[i].c = -1;
    TextRemoveWindowNow(MenuGlobal_8014F6B0);
    TextRemoveWindowNow(MenuGlobal_8014F6BC);
    func_8014F0C8(cnt);
}
