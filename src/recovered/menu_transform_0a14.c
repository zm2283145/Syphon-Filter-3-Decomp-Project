#include "sf3/recovered.h"

int32_t MenuTransform_0A14(const int32_t *input, uint32_t *output)
{
    int32_t low = input[2] / 175 - 13;
    int32_t high = input[0] / 197 - 4;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}
