#include "sf3/recovered.h"

int32_t NPCDeltaToPathPoint(const uint8_t *path, const uint8_t *object,
                            uint32_t index, uint32_t *output)
{
    register const uint8_t *point __asm__("$2") =
        (const uint8_t *)(index * 12 + (uintptr_t)path);
    const uint32_t *position =
        (const uint32_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    uint32_t delta[3];

    __asm__ volatile ("" : "+r" (point));
    delta[0] = *(const int16_t *)(point + 0) - position[0];
    delta[1] = 0;
    delta[2] = *(const int16_t *)(point + 4) - position[2];
    return GTEMath_VectorNormal(delta, output);
}

int32_t NPCPathDeltaToAction(uint32_t unused, const uint8_t *object,
                             const uint32_t *target, uint32_t *output)
{
    const uint32_t *position =
        (const uint32_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    uint32_t delta[3];

    delta[0] = target[0] - position[0];
    delta[1] = 0;
    delta[2] = target[2] - position[2];
    return GTEMath_VectorNormal(delta, output);
}
