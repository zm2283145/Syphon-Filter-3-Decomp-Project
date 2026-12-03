/* SF3 retail BIN/MENU.OVL +0x3798: iLeaveWeapon. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round102.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
/* SF3 offset 0x1DCCC replaces SF2 0x1CFF4. */
#include "sf2/recovered.h"

void iLeaveWeapon(int32_t mode)
{
    extern uint32_t MenuGlobal_8014F6C4;
    extern SfAddress MenuGlobal_80117688;
    extern SfAddress MenuGlobal_80122720;
    extern void MenuCallee_800A6BA0(void);
    extern void MenuCallee_80012918(SfAddress first, uint8_t *second);
    uint8_t *entry;
    SfAddress first;
    int32_t i;
    if (!(MenuGlobal_8014F6C4 & 0x40)) {
        MenuCallee_800A6BA0();
    }
    if (mode == 5) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80117688 + 0x1DCCC);
    first = MenuGlobal_80122720;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_80012918(first, entry);
        }
    }
}
