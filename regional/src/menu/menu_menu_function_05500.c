/* PAL builds: the same routine as src/recovered/menu_menu_function_05500.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
/* SF3 retail BIN/MENU.OVL +0x56CC: MenuFunction_05500. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round75.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void MenuFunction_05500(void)
{
    extern SfAddress menuPool_80122720;
    extern SfAddress menuBase_80117688;
    extern uint32_t menuFlags_8014F6C4;
    extern SfAddress MenuCallee_80026460(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80149520(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80117688;
    uint8_t *source = base + (0x1DC74 + SF3_PAL_MENU_DELTA_B);
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80026460((uint8_t *)(uintptr_t)menuPool_80122720 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_80122720 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + (0x1DC9C + SF3_PAL_MENU_DELTA_B)) = first;
    second = MenuCallee_80026460(pool2, source2);
    flags = menuFlags_8014F6C4;
    *(SfAddress *)(base + (0x1DCC8 + SF3_PAL_MENU_DELTA_B)) = second;
    menuFlags_8014F6C4 = flags | 0x80;
    MenuCallee_80149520(-1);
}
