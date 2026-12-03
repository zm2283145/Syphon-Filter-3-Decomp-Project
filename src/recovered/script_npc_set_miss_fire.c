#include "sf3/script.h"

void ssNpcSetMissFire(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->miss_fire = enable;
}
