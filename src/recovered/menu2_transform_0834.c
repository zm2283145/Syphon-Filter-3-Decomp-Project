#include "sf3/recovered.h"

int32_t MenuTransform_0834(const int32_t *input, uint32_t *output)
{
    int32_t low = input[2] / 54 - 51;
    int32_t high = input[0] / 56 + 21;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}