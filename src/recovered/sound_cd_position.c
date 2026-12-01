#include "sf3/recovered.h"

/* A separate mapped sound entry has the same complete decoder body. */
int32_t snd_CDPosToLong(const uint8_t *position)
{
    return (((position[0] >> 4) * 10 + (position[0] & 15)) * 60
            + ((position[1] >> 4) * 10 + (position[1] & 15))) * 75
        + ((position[2] >> 4) * 10 + (position[2] & 15)) - 150;
}

uint8_t *snd_CDLongToPos(uint32_t sector, uint8_t *position)
{
    uint32_t total = sector + 150u;
    uint32_t seconds = total / 75u;
    uint32_t minutes = seconds / 60u;
    uint32_t frames = total % 75u;
    seconds %= 60u;
    position[2] = (frames / 10u) * 16u + frames % 10u;
    position[1] = (seconds / 10u) * 16u + seconds % 10u;
    position[0] = (minutes / 10u) * 16u + minutes % 10u;
    return position;
}
