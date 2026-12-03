#include "sf3/recovered.h"

// SYM menuFlags_801223F4=0x801223F4
extern uint32_t menuFlags_801223F4;

int32_t MenuFunction_037C0(int32_t index)
{
    if (menuFlags_801223F4 & 1) {
        if (index == 0)
            return 0;
        index--;
    }
    if ((menuFlags_801223F4 & 4) && index == 0)
        return 2;
    return -1;
}
