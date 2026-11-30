#include "sf3/recovered.h"

void CollisionGetHumanSphereCenter(const uint8_t *gobj, int32_t y_offset,
                                   int32_t *center)
{
    const uint8_t *collision = (const uint8_t *)(uintptr_t)
                               *(const SfAddress *)(gobj + 0x0c);
    int32_t adjusted;
    center[0] = *(const int16_t *)(collision + 0x108);
    center[1] = *(const int16_t *)(collision + 0x10a);
    adjusted = *(volatile int32_t *)&center[1] + y_offset;
    center[2] = *(const int16_t *)(collision + 0x10c);
    center[1] = adjusted;
}
