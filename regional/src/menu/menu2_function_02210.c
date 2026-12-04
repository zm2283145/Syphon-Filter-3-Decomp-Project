/* PAL builds: the same routine as src/recovered/menu2_function_02210.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

// SYM menuBase_80117688=0x80117688
// SYM MenuCallee_800A6998=0x800A6998
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_80148A20=0x80148A20
// SYM MenuCallee_8014807C=0x8014807C
// SYM MenuFunction_02130=0x80148A80
// SYM MenuCallee_80148904=0x80148904
// SYM MenuCallee_801477CC=0x801477CC
extern SfAddress menuBase_80117688;
extern void MenuCallee_800A6998(void);
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_80148A20(int32_t selection);
extern void MenuCallee_8014807C(SfAddress entry, int32_t a, int32_t b, void (*callback)(void));
extern void MenuFunction_02130(void);
extern uint8_t MenuCallee_80148904(void);
extern void MenuCallee_801477CC(int32_t a, int32_t b);

void MenuFunction_02210(void)
{
    SfAddress *list = (SfAddress *)(uintptr_t)(menuBase_80117688 + (15104 + SF3_PAL_MENU_DELTA_A));
    SfAddress *entry = list;
    int32_t i;

    for (i = 0; i < 40; i++, entry++) {
        if (!*entry)
            MenuCallee_800A6998();
    }
    MenuCallee_8014807C(list[MenuCallee_80148A20(menuSelection_8014F1E8)], 1, 0, MenuFunction_02130);
    if (MenuCallee_80148904())
        MenuCallee_801477CC(3, 4);
    else
        MenuCallee_801477CC(4, 10);
}
