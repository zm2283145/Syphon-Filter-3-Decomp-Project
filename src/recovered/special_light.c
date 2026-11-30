#include "sf3/recovered.h"

void ObjectSpecialLightDataInit(uint32_t *block, uint32_t a1, uint32_t a2,
                                uint32_t a3)
{
    int32_t i;
    uint32_t fill;
    block[0] = 0;
    fill = (uint32_t)-1;
    for (i = 11; i >= 0; --i)
        block[1 + i] = fill;
    block[13] = (uint32_t)-1;
    block[14] = a1;
    block[15] = a2;
    block[16] = a3;
}
