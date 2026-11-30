#include "sf3/recovered.h"

uint32_t iBonesModGetSkeletonState(uint8_t a0, uint8_t a1, uint8_t a2,
                                   uint8_t a3, uint8_t a4, uint8_t a5)
{
    uint32_t state = a0 != 0;
    if (a1) state = 2;
    if (a2) state = 3;
    if (a3) state = 4;
    if (a4) state = 5;
    if (a5) state = 6;
    return state;
}
