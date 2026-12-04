#include <stdint.h>
#include <stddef.h>

/* Name from the SF2 prototype SYPHON.MAP. */
int iModifyAnimateFactor(unsigned char increase, int *factor)
{
    if (increase) {
        if (*factor >= 12)
            return 0;
        *factor += 1;
    } else {
        if (*factor < 0)
            return 0;
        *factor -= 1;
    }
    return 1;
}