/* PAL builds: the same routine as src/recovered/menu_i_initialize_option.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
/* SF3 retail BIN/MENU.OVL +0x6798: iInitializeOption. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round105.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
/* SF3 offset 0x6C74 replaces SF2 0x5F9C. */
#include "sf2/recovered.h"

void iInitializeOption(void)
{
    extern uint32_t MenuGlobal_8014F6C4;
    extern SfAddress MenuGlobal_80117688;
    extern uint8_t MenuGlobal_8014F830;
    extern int32_t MenuCallee_8008F4F4(int32_t index);
    extern void MenuCallee_8014833C(uint8_t *entry, int32_t id, int32_t size, int32_t value);
    extern int32_t MenuCallee_8008F4A0(void);
    extern void MenuCallee_80148210(uint8_t *destination, uint8_t value, int32_t option);
    int32_t index = 0;
    int32_t id = SF3_PAL_MENU_FIRST_OPTION_ID;
    int32_t offset = 0;
    MenuGlobal_8014F6C4 &= ~0x40;
    do {
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80117688 + (0x6C74 + SF3_PAL_MENU_DELTA_B));
        int32_t value = MenuCallee_8008F4F4(index++);
        MenuCallee_8014833C(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_80148210(&MenuGlobal_8014F830, MenuCallee_8008F4A0(), 0);
}
