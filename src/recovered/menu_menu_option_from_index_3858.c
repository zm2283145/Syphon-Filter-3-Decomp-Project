/* SF3 retail BIN/MENU.OVL +0x3858 and +0x38D4 (one 352-byte .text). Names are guesses.
 * +0x3858 maps a visible-entry index to one of
 * three option ids enabled by bits 0..2 of a flag word (-1 when none). */
#include "sf2/recovered.h"

extern uint32_t menuOptionFlags_801223F4;

int32_t MenuOptionFromIndex_3858(int32_t index)
{
    if (menuOptionFlags_801223F4 & 1) {
        if (index == 0) {
            return 0;
        }
        index--;
    }
    if (menuOptionFlags_801223F4 & 2) {
        if (index == 0) {
            return 1;
        }
        index--;
    }
    if (menuOptionFlags_801223F4 & 4) {
        if (index == 0) {
            return 2;
        }
    }
    return -1;
}

/* +0x38D4: same instruction shape as MENU2 MenuFunction_03814 (menu2_function_03814.c).
 * Redraws the current entry around a value change and refreshes the instruction bar. */
typedef struct MenuEntry { int32_t type; void *text; int32_t extra; } MenuEntry;
extern int32_t menuCount_8014F9A4;
extern int32_t menuCurrent_8014F6C0;
extern MenuEntry menuEntries_8014FC88[];
extern uint8_t menuActivated_801223E4;
extern void MenuCallee_80148210(MenuEntry *entry, int32_t state, int32_t mode);
extern void MenuCallee_80148E54(int32_t value);
extern void iDrawInstructions(int32_t a, int32_t b);

void MenuFunction_038D4(int32_t value)
{
    if (menuCount_8014F9A4 > 0) {
        if (!MenuOptionFromIndex_3858(menuCurrent_8014F6C0))
            MenuCallee_80148210(&menuEntries_8014FC88[menuCurrent_8014F6C0], menuActivated_801223E4, 0);
        MenuCallee_80148E54(value);
        if (!MenuOptionFromIndex_3858(menuCurrent_8014F6C0)) {
            MenuCallee_80148210(&menuEntries_8014FC88[menuCurrent_8014F6C0], menuActivated_801223E4, 1);
            iDrawInstructions(4, 10);
        } else {
            iDrawInstructions(0, 4);
        }
    } else {
        iDrawInstructions(4, 10);
    }
}
