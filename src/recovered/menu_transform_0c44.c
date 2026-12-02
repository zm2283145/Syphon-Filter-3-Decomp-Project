#include "sf3/recovered.h"

int32_t MenuTransform_0C44(const int32_t *input, uint32_t *output)
{
    int32_t low = input[0] / 155 + 65;
    int32_t high = input[2] / -153 + 53;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}
