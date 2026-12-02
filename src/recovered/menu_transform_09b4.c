#include "sf3/recovered.h"

int32_t MenuTransform_09B4(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 104 - 199;
    int32_t y = input[2] / -103 + 154;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}
