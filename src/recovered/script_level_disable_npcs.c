#include "sf3/script.h"

/* gLevelGameObjCount is the SF2 prototype SYPHON.MAP counterpart name. */
extern int32_t gLevelGameObjCount;

void ssLevelDisableNPCs(void)
{
    int32_t i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        SfAddress gobj = gGobjArray[i];

        if (*(uint8_t *)(uintptr_t)(gobj + 0x26u) == 2) {
            *(uint8_t *)(uintptr_t)(gobj + 0x27u) |= 2;
        }
    }
}
