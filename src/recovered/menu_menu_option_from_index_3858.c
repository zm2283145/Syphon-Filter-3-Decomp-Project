/* SF3 retail BIN/MENU.OVL +0x3858. Name is a guess: maps a visible-entry index to one of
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
