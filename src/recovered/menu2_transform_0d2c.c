#include "sf3/recovered.h"

int32_t MenuTransform_0D2C(const int32_t *input, uint32_t *output)
{
    int32_t low;
    int32_t high;
    if (input[1] > -400) {
        low = input[0] / 42 - 70;
        high = input[2] / -42 + 23;
    } else {
        low = input[0] / 59 - 177;
        high = input[2] / -58 + 38;
    }
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}
