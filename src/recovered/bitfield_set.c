#include "sf3/recovered.h"

void BFSet(uint32_t *destination, const uint32_t *source, int32_t bit)
{
    int32_t word = bit >> 5;
    int32_t stop = -1;
    uint32_t *out = (uint32_t *)(uintptr_t)
                    ((uintptr_t)(word * 4) + (uintptr_t)destination);
    const uint32_t *in = (const uint32_t *)(uintptr_t)
                         ((uintptr_t)(word * 4) + (uintptr_t)source);
    do {
        *out |= *in;
        --in;
        --out;
        --word;
    } while (word != stop);
}
