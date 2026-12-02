#include "sf3/recovered.h"

extern uint8_t sf3_hanimation_records[];

void EGSHAnimationInit(void)
{
    int32_t offset;

    for (offset = 2236; offset >= 0; offset -= 172)
        *(uint32_t *)(sf3_hanimation_records + offset) = 0;
}
