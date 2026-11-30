#include "sf3/recovered.h"

void iMovementInfoInitPathInfo(uint32_t *movement)
{
    movement[0x124 / 4] = 0;
    movement[0x128 / 4] = 0;
    movement[0x12c / 4] = 0;
    movement[0x130 / 4] = 0;
    movement[0x134 / 4] = 0;
    movement[0x138 / 4] = 0;
    movement[0x140 / 4] = 0;
    movement[0x144 / 4] = 0;
    movement[0x148 / 4] = 0;
    movement[0x14c / 4] = 0;
}
