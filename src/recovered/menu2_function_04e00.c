#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
// SYM menuMode_8014F4E0=0x8014F4E0

extern uint32_t menuFlags_801223F4;
extern int32_t menuMode_8014F4E0;

void MenuFunction_04E00(void)
{
    uint32_t flags = menuFlags_801223F4;
    if (flags & 4)
        menuMode_8014F4E0 = 8;
    else if (flags & 1)
        menuMode_8014F4E0 = 8;
}
