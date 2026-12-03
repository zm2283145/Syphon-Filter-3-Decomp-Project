#include "sf3/recovered.h"

/* Global names from the SF2 prototype SYPHON.MAP counterparts. */
extern uint32_t npcCluelessVisibilityOverride;
extern uint32_t npcCombatVisibilityOverride;

void ssNpcSetVisibilityDistances(uint16_t clueless, uint32_t combat)
{
    npcCluelessVisibilityOverride = clueless;
    npcCombatVisibilityOverride = combat;
}
