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
    uint8_t *source = base + 0x1DC74;
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80026460((uint8_t *)(uintptr_t)menuPool_80122720 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_80122720 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + 0x1DC9C) = first;
    second = MenuCallee_80026460(pool2, source2);
    flags = menuFlags_8014F6C4;
    *(SfAddress *)(base + 0x1DCC8) = second;
    menuFlags_8014F6C4 = flags | 0x80;
    MenuCallee_80149520(-1);
}
