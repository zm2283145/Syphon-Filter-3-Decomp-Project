/* PAL builds: the same routine as src/recovered/menu2_update.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

// SYM menuTime_801223B8=0x801223B8
// SYM menuNextUpdate_8014F468=0x8014F468
// SYM menuEndTime_8014F46C=0x8014F46C
// SYM menuWord_8014F478=0x8014F478
// SYM menuTables_8014F484=0x8014F484
// SYM menuFlag_801219AC=0x801219AC
// SYM menuBase_80117688=0x80117688
// SYM mCursorStep=0x8014F748
// SYM MenuCallee_8014E684=0x8014E684
// SYM MenuCallee_80062D10=0x80062D10
// SYM MenuCallee_8014E2D4=0x8014E2D4
// SYM MenuCallee_8014EC28=0x8014EC28
// SYM MenuCallee_8014D33C=0x8014D33C
// SYM MenuCallee_800C54EC=0x800C54EC
// SYM MenuCallee_8014D66C=0x8014D66C
// SYM MenuCallee_800AA6AC=0x800AA6AC
// SYM MenuCallee_8005DC60=0x8005DC60
typedef struct MenuSlotTable { uint8_t unknown0[24]; void (*update)(void); uint8_t unknown28[4]; } MenuSlotTable;
extern uint32_t menuTime_801223B8;
extern uint32_t menuNextUpdate_8014F468;
extern uint32_t menuEndTime_8014F46C;
extern int32_t menuWord_8014F478;
extern MenuSlotTable menuTables_8014F484[];
extern int32_t menuFlag_801219AC;
extern SfAddress menuBase_80117688;
extern int32_t mCursorStep[2];
extern void MenuCallee_8014E684(void);
extern void MenuCallee_80062D10(int32_t a, int32_t b);
extern void MenuCallee_8014E2D4(void);
extern void MenuCallee_8014EC28(int32_t a);
extern void MenuCallee_8014D33C(void);
extern void MenuCallee_800C54EC(uint8_t *fade);
extern void MenuCallee_8014D66C(void);
extern void MenuCallee_800AA6AC(void);
extern void MenuCallee_8005DC60(void);

void MenuExecute(void)
{
    uint8_t *fade;

    if (menuTime_801223B8 < menuNextUpdate_8014F468)
        MenuCallee_8014E684();
    if (!menuFlag_801219AC) {
        MenuCallee_80062D10(0, 8);
        MenuCallee_8014E2D4();
    }
    if (menuTime_801223B8 == menuEndTime_8014F46C) {
        MenuCallee_8014EC28(-1);
    } else if (menuEndTime_8014F46C < menuTime_801223B8) {
        if (menuTables_8014F484[menuWord_8014F478].update)
            menuTables_8014F484[menuWord_8014F478].update();
    }
    if (!(menuTime_801223B8 < menuNextUpdate_8014F468)) {
        fade = (uint8_t *)(uintptr_t)(menuBase_80117688 + (0x1E6B0 + SF3_PAL_MENU_DELTA_B));
        if (mCursorStep[0] || mCursorStep[1])
            MenuCallee_8014D33C();
        MenuCallee_800C54EC(fade);
        if (*fade != 26)
            *fade = (*fade + 26) >> 1;
        MenuCallee_8014D66C();
        MenuCallee_800AA6AC();
        MenuCallee_8005DC60();
    }
}
