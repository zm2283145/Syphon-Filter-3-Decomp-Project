/* PAL builds: the same routine as src/recovered/menu2_leave_weapon.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

void iLeaveWeapon(int32_t mode)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern SfAddress MenuGlobal_8011F9C4;
    extern void MenuCallee_800A40C0(void);
    extern void MenuCallee_8001285C(SfAddress first, uint8_t *second);
    uint8_t *entry;
    SfAddress first;
    int32_t i;
    if (!(MenuGlobal_8014AC44 & 0x40)) {
        MenuCallee_800A40C0();
    }
    if (mode == 5) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + (0x1DCCC + SF3_PAL_MENU_DELTA_B));
    first = MenuGlobal_8011F9C4;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_8001285C(first, entry);
        }
    }
}
