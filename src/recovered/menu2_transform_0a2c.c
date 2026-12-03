#include "sf3/recovered.h"

int32_t MenuTransform_0A2C(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / -88 - 38;
    int32_t y = input[2] / 98 - 84;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}
