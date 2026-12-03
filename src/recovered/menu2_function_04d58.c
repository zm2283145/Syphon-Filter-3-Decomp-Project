#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
// SYM menuItems_8014F778=0x8014F778
// SYM menuTextA_8014FBD0=0x8014FBD0
// SYM menuTextB_8014FBD8=0x8014FBD8
// SYM menuByte_80121B78=0x80121B78
// SYM menuCount_8014F4A0=0x8014F4A0
typedef struct MenuItem { int32_t type; void *text; int32_t extra; } MenuItem;
extern uint32_t menuFlags_801223F4;
extern MenuItem menuItems_8014F778[];
extern uint8_t menuTextA_8014FBD0[];
extern uint8_t menuTextB_8014FBD8[];
extern uint8_t menuByte_80121B78;
extern int32_t menuCount_8014F4A0;

void MenuFunction_04D58(void)
{
    MenuItem *item = menuItems_8014F778;
    uint32_t flags = menuFlags_801223F4;

    if (flags & 1) {
        item->type = 3;
        item->text = menuTextA_8014FBD0;
        item++;
    }
    if (menuByte_80121B78 && (flags & 4)) {
        item->type = 0;
        item->text = menuTextB_8014FBD8;
        item++;
    }
    menuCount_8014F4A0 = item - menuItems_8014F778;
}
