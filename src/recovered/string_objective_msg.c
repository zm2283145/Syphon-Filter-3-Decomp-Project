#include "sf3/recovered.h"

/* gStringTable is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress gStringTable[];

void StringObjectiveMsg(SfAddress *message, uint32_t unused, uint8_t complete, uint8_t primary)
{
    if (complete) {
        if (primary) {
            *message = gStringTable[5];
        } else {
            *message = gStringTable[6];
        }
    } else {
        *message = gStringTable[7];
    }
}
