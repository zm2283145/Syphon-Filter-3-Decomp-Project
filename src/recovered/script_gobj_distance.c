#include "sf3/script.h"

/* ssData is the SF2 prototype SYPHON.MAP name of the counterpart global. */
extern int32_t ssData;

int32_t ssDistGobjToGobj(int16_t first, int16_t second);

void ssGobjDistanceFcn(int16_t first, int16_t second)
{
    ssData = ssDistGobjToGobj(first, second) >> 5;
}
