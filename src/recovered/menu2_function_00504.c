#include "sf3/recovered.h"

int32_t MenuFunction_00504(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 37 - 24;
    int32_t y = input[2] / -37 - 104;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}
