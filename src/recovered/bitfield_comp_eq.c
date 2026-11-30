#include "sf3/recovered.h"

uint32_t BFCompEQ(const uint32_t *left, const uint32_t *right, int32_t bit)
{
    int32_t word = bit >> 5;
    int32_t index = word;
    uint32_t count = 0;
    int32_t stop = -1;
    const uint32_t *right_end = (const uint32_t *)(uintptr_t)
                                ((uintptr_t)(word * 4) + (uintptr_t)right);
    const uint32_t *left_end = (const uint32_t *)(uintptr_t)
                               ((uintptr_t)(word * 4) + (uintptr_t)left);
    do {
        if ((*left_end & *right_end) == *right_end)
            ++count;
        --right_end;
        --index;
        --left_end;
    } while (index != stop);
    return count == (uint32_t)(word + 1);
}
