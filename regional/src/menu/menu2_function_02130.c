/* PAL builds: the same routine as src/recovered/menu2_function_02130.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

// SYM menuState_8012D79C=0x8012D79C
// SYM menuIndex_8014F47C=0x8014F47C
// SYM menuTable_8014F8F8=0x8014F8F8
// SYM MenuCallee_80148904=0x80148904
// SYM menuBase_80117688=0x80117688
// SYM gTextCamera=0x80122720
// SYM EGSDisplayDeleteSprite=0x80012918
// SYM MenuCallee_8014E74C=0x8014E74C
// SYM MenuCallee_80148A20=0x80148A20
// SYM MenuCallee_8006606C=0x8006606C
// SYM MenuCallee_80148180=0x80148180
typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
extern SfAddress menuState_8012D79C;
extern uint8_t menuIndex_8014F47C;
extern MenuPair menuTable_8014F8F8[];
extern uint8_t MenuCallee_80148904(void);
extern SfAddress menuBase_80117688;
extern void MenuCallee_8014E74C(void);
extern int32_t MenuCallee_80148A20(int32_t index);
extern void MenuCallee_8006606C(SfAddress state, int32_t value, int32_t c);
extern void MenuCallee_80148180(int32_t a, int32_t b, int32_t c, int32_t d);

void MenuFunction_02130(void)
{
    SfAddress state = menuState_8012D79C;
    int32_t index = menuTable_8014F8F8[menuIndex_8014F47C].second;

    if (MenuCallee_80148904()) {
        uint8_t *entry = (uint8_t *)(uintptr_t)menuBase_80117688 + (index * 44 + (0x1DCCC + SF3_PAL_MENU_DELTA_B));
        if (*(SfAddress *)(entry + 40))
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, entry);
        MenuCallee_8014E74C();
        MenuCallee_8006606C(state, MenuCallee_80148A20(index), 0);
    } else {
        MenuCallee_80148180(72, 0, 0, 0);
    }
}
