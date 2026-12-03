/* SF3 retail BIN/MENU.OVL +0x684C: iInitializeLevel. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round107.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iInitializeLevel(void)
{
    typedef struct MenuLevelEntry { SfAddress flag, first, second; } MenuLevelEntry;
    extern MenuLevelEntry MenuTable_8014FD18;
    extern uint32_t MenuSource_8014FBB8;
    extern uint32_t MenuSource_8013C3B8;
    extern int16_t MenuShort_8012E2C4;
    extern int32_t MenuGlobal_8014F6C0;
    MenuLevelEntry *entry;
    uint32_t *first;
    uint32_t *second;
    int32_t index;
    entry = &MenuTable_8014FD18;
    index = 0;
    second = &MenuSource_8014FBB8;
    first = &MenuSource_8013C3B8;
    do {
        entry->flag = 0;
        entry->first = (SfAddress)(uintptr_t)first;
        entry->second = (SfAddress)(uintptr_t)second;
        entry++;
        second++;
        index++;
        first++;
    } while (index < 19);
    MenuGlobal_8014F6C0 = MenuShort_8012E2C4;
}
