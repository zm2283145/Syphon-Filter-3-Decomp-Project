#include "sf3/script.h"

void ssNpcSetTargetHitProbability(int16_t index, uint32_t probability)
{
    SS_NPC_AI(index)->hit_probability = probability;
}
