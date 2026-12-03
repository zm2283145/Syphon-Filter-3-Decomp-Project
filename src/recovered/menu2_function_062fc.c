#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
// SYM menuItem_8014F778=0x8014F778
// SYM menuByte_801223E4=0x801223E4
// SYM MenuCallee_801481B0=0x801481B0
// SYM menuCount_8014F4A0=0x8014F4A0
// SYM MenuCallee_80147988=0x80147988
extern uint32_t menuFlags_801223F4;
extern uint8_t menuItem_8014F778[];
extern uint8_t menuByte_801223E4;
extern void MenuCallee_801481B0(uint8_t *item, int32_t state, int32_t mode);
extern int32_t menuCount_8014F4A0;
extern void MenuCallee_80147988(int32_t a, int32_t b, int32_t c, int32_t d);

void MenuFunction_062FC(void)
{
    int32_t count = 0;
    if (menuFlags_801223F4 & 1) {
        count = 1;
        MenuCallee_801481B0(menuItem_8014F778, menuByte_801223E4, 0);
    }
    if (menuFlags_801223F4 & 4)
        count++;
    menuCount_8014F4A0 = count;
    if (count == 0)
        MenuCallee_80147988(0, 0, 0, 0);
}
