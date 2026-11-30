#include "sf3/recovered.h"

int32_t EGSDisplaySetFogColor(uint8_t *state, const uint8_t *color)
{
    uint8_t value;
    value = color[0];
    state[16] = value;
    state[236] = value;
    value = color[1];
    state[17] = value;
    state[237] = value;
    value = color[2];
    state[18] = value;
    state[238] = value;
    return 0;
}
