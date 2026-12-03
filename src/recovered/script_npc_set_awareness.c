#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetAwareness (same position between ssNpcSetAggression and
 * ssNpcSetCoverFire); SF3 forwards to npcForceAwarenessLevel. The level argument passes through in a1. */
extern SfAddress *gGobjArray_far[];
void npcForceAwarenessLevel();

void ssNpcSetAwareness(int16_t npc, uint32_t level)
{
    npcForceAwarenessLevel(gGobjArray_far[0][npc], level);
}