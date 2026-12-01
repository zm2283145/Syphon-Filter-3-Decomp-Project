#include "sf3/recovered.h"

uint32_t EGSDisplayPointSourceOn(uint32_t *light)
{
    if (light[0] || !light[1])
        return 0;
    light[0] = EGSListAdd(&sf3_point_source_head, (SfAddress)(uintptr_t)light);
    return 1;
}

uint32_t EGSDisplayPointSourceOff(uint32_t *light)
{
    if (!light[0])
        return 0;
    EGSListRemove(&sf3_point_source_head, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}
