#include "sf3/recovered.h"

int32_t MenuTransform_0AF0(const int32_t *input, uint32_t *output)
{
    int32_t low;
    int32_t high;
    if (input[2] > -5000) {
        low = input[2] / 31 - 69;
        high = input[0] / 35 - 5;
    } else {
        low = input[2] / 64 + 328;
        high = input[0] / 68 - 2;
    }
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}
