#include "sf3/recovered.h"

uint32_t MovementBasicInfoUpdateCurrent(uint32_t *movement)
{
    *(SfOffset4 *)(movement + 0) = *(const SfOffset4 *)(movement + 16);
    *(SfOffset4 *)(movement + 4) = *(const SfOffset4 *)(movement + 20);
    *(SfOffset4 *)(movement + 8) = *(const SfOffset4 *)(movement + 24);
    *(SfOffset4 *)(movement + 12) = *(const SfOffset4 *)(movement + 28);
    return 1;
}
