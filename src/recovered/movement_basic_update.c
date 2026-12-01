#include "sf3/recovered.h"

uint32_t MovementBasicInfoUpdate(uint32_t *movement,
                                 const SfOffset4 *position)
{
    *(SfOffset4 *)(movement + 16) = *position;
    movement[20] = movement[16] - movement[0];
    movement[21] = movement[17] - movement[1];
    movement[22] = movement[18] - movement[2];
    movement[20] <<= 12;
    movement[21] <<= 12;
    movement[22] <<= 12;
    *(SfOffset4 *)(movement + 24) = *(const SfOffset4 *)(movement + 20);
    movement[28] = movement[24] - movement[8];
    movement[29] = movement[25] - movement[9];
    movement[30] = movement[26] - movement[10];
    return 1;
}
