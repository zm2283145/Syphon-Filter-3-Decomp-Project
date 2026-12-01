#include "sf3/recovered.h"

int32_t EGSDisplayFogOn(uint8_t *display)
{
    display[0xf0] = 1;
    return 0;
}
