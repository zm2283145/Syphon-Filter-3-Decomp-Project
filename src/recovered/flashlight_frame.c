#include "sf3/recovered.h"

void EGSDisplayFlashlightFrame(uint32_t *light, SfAddress frame,
                               uint8_t enabled)
{
    light[1] = enabled != 0;
    light[2] = frame;
}
