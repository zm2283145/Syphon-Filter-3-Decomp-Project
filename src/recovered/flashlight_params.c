#include "sf3/recovered.h"

void EGSDisplayFlashlightParams(uint32_t *light, uint32_t red,
                                uint32_t green, uint32_t blue)
{
    light[3] = red;
    light[4] = green;
    light[5] = blue;
}
