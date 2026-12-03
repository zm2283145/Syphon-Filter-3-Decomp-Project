#include <stdint.h>
#include <stddef.h>

/* Clears every bit of a bit field that is set in a mask (or the whole word
 * when no mask is given), walking down from the word holding bit `bits`.
 * Name from the SF2 prototype SYPHON.MAP. */
void BFClear(unsigned int *field, unsigned int *mask, int bits)
{
    unsigned int offset = (bits >> 5) * 4;
    unsigned int *p = (unsigned int *)(offset + (unsigned int)field);
    unsigned int *q = (unsigned int *)(offset + (unsigned int)mask);
    unsigned int *stop = field - 1;
    do {
        if (mask == NULL)
            *p = 0;
        else
            *p &= ~*q;
        p--;
        q--;
    } while (p != stop);
}