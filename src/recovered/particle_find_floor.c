/* ParticleFindFloor: name by position from the SF2 prototype SYPHON.MAP; gLevData2 starts with a count of floor heights (layout guess). */
#include <stdint.h>
extern int16_t *gLevData2;

int ParticleFindFloor(int y)
{
    int16_t *table = gLevData2;
    int result = y;
    int count = table[0];
    int16_t *h = table + 1;
    int i;

    for (i = 0; i < count; i++) {
        if (h[i] - 128 < y) {
            result = h[i] - 64;
            break;
        }
    }
    return result;
}


