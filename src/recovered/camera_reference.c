#include "sf3/recovered.h"

void EGSCameraSetReferenceAnim(uint8_t *camera, uint8_t *animation)
{
    uint32_t frame;
    *(uint32_t *)(camera + 0x134) = 1;
    *(SfAddress *)(camera + 0x9c) = (SfAddress)(uintptr_t)animation;
    *(SfAddress *)(camera + 0x138) = (SfAddress)(uintptr_t)(camera + 0xf8);
    *(uint32_t *)(camera + 0x104) = 0;
    frame = *(uint32_t *)(animation + 0x18);
    *(SfAddress *)(camera + 0xf8) = (SfAddress)(uintptr_t)animation;
    *(uint32_t *)(camera + 0xfc) = frame;
}
