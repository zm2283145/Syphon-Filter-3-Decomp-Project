/* EGSMath_ValueLimitMagnitude: name from the SF2 prototype SYPHON.MAP. The result lives in memory, written through a pointer, as in retail. */
#include <stdint.h>

int32_t EGSMath_ValueLimitMagnitude(int32_t value, int32_t limit)
{
    int32_t result;
    int32_t *p = &result;

    if (value > limit || value < (limit = -limit)) {
        *p = limit;
    } else {
        *p = value;
    }
    return result;
}

