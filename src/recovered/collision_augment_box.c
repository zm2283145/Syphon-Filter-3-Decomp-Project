#include "sf3/recovered.h"

/* Preserve branchless masks and retail register lifetimes. */
void iCollisionAugmentBox(const int32_t *delta, uint32_t *box)
{
    register int32_t amount __asm__("$3") = delta[0];
    register int32_t upper __asm__("$6");
    register uint32_t current __asm__("$3");
    register int32_t sign __asm__("$6");
    register int32_t last __asm__("$4");
    uint32_t lower_current;
    uint32_t positive;
    amount &= amount >> 31;
    box[0] += (uint32_t)amount;
    amount = delta[1];
    amount &= amount >> 31;
    box[1] += (uint32_t)amount;
    amount = delta[2];
    lower_current = box[2];
    sign = amount >> 31;
    __asm__("" : "=r"(amount) : "0"(amount), "r"(sign), "r"(lower_current));
    amount &= sign;
    box[2] = lower_current + (uint32_t)amount;
    upper = delta[0];
    current = box[4];
    positive = (uint32_t)(upper > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(upper));
    upper &= 0u - positive;
    current += (uint32_t)upper;
    box[4] = current;
    upper = delta[1];
    current = box[5];
    positive = (uint32_t)(upper > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(upper));
    upper &= 0u - positive;
    current += (uint32_t)upper;
    box[5] = current;
    last = delta[2];
    current = box[6];
    positive = (uint32_t)(last > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(last));
    last &= 0u - positive;
    current += (uint32_t)last;
    box[6] = current;
}
