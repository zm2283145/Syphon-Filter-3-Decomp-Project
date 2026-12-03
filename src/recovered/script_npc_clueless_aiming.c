#include "sf3/script.h"

void ssNpcSetCluelessAiming(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->clueless_aiming = enable;
}
