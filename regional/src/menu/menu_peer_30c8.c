/* PAL builds: the same routine as src/recovered/menu_peer_30c8.c with the menu-state offsets that moved
 * in the PAL releases written as base + delta. SF3_PAL_MENU_DELTA_A (0x28C, all PAL)
 * shifts fields from 0x3B00, SF3_PAL_MENU_DELTA_B (language dependent) the fields from
 * 0x6C74 on; SF3_PAL_MENU_FIRST_OPTION_ID is the first option id. Values per build:
 * regional/overlay_sources.json. */
#include "sf3/recovered.h"

extern SfAddress menuHeap_30C8;
extern void MenuCallee_30C8(void *slot);

void MenuFunction_030C8(void)
{
    uint8_t *slot = (uint8_t *)(uintptr_t)(menuHeap_30C8 + (0x6C74 + SF3_PAL_MENU_DELTA_B));
    int32_t index;
    for (index = 0; index < 3; ++index, slot += 0x70)
        MenuCallee_30C8(slot);
}
