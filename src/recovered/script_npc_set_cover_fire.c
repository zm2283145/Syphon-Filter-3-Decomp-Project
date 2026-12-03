#include "sf3/script.h"

void ssNpcSetCoverFire(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->cover_fire = enable;
}
