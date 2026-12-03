#include "sf3/recovered.h"

/* gFlashlightList is the SF2 prototype SYPHON.MAP name of the GP-relative
 * flashlight list head. A light's first word holds its list node; the word
 * at +8 must be set before it can be switched on. */
extern SfAddress gFlashlightList;

uint32_t EGSDisplayFlashlightOn(uint32_t *light)
{
    if (light[0] || !light[2])
        return 0;
    light[0] = EGSListAdd(&gFlashlightList, (SfAddress)(uintptr_t)light);
    return 1;
}

uint32_t EGSDisplayFlashlightOff(uint32_t *light)
{
    if (!light[0])
        return 0;
    EGSListRemove(&gFlashlightList, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}