#include "sf3/recovered.h"

void EGSDisplayFlashlightInit(uint32_t *light)
{
    uint32_t mask = 0x00ffffff;
    int32_t i = 3;
    uint32_t *field = light + 3;
    light[3] = 0x50;
    light[4] = 0x0e;
    light[0] = 0;
    light[2] = 0;
    light[1] = 0;
    light[5] = 6;
    light[6] = 0;
    light[7] = mask;
    do {
        field[16] = 0;
        --i;
        --field;
    } while (i >= 0);
}
