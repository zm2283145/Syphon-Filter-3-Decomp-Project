#include "sf3/recovered.h"

int32_t MenuFunction_00980(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 87 - 18;
    int32_t y = input[2] / -86 - 76;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}
