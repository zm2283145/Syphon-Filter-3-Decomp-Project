#include "sf3/recovered.h"

uint32_t MovementBasicInfoReset(uint32_t *movement,
                                const SfOffset4 *initial)
{
    if (initial) {
        *(SfOffset4 *)(movement + 0) = *initial;
        *(SfOffset4 *)(movement + 16) = *initial;
    }
    movement[4] = 0;
    movement[5] = 0;
    movement[6] = 0;
    movement[8] = 0;
    movement[9] = 0;
    movement[10] = 0;
    movement[12] = 0;
    movement[13] = 0;
    movement[14] = 0;
    movement[20] = 0;
    movement[21] = 0;
    movement[22] = 0;
    movement[24] = 0;
    movement[25] = 0;
    movement[26] = 0;
    movement[28] = 0;
    movement[29] = 0;
    movement[30] = 0;
    return 1;
}
