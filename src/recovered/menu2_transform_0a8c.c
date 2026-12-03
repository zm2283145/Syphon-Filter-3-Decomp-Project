#include "sf3/recovered.h"

int32_t MenuTransform_0A8C(const int32_t *input, uint32_t *output)
{
    int32_t low = input[2] / 94 - 163;
    int32_t high = input[0] / 94 - 4;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}
