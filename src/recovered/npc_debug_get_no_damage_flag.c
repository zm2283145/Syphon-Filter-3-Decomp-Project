#include "sf3/recovered.h"

/* NPCDebugGetNoDamageFlag: SYPHON.MAP name by position (SF2: NPCSetShooting, NPCDebugGetNoDamageFlag follow
 * NPCGetVisibilityDistance; SF3 keeps only the getter, same 12 bytes as SF2). Returns 1 when NPC shooting is
 * disabled. gNPCShooting is a guessed name for the flag NPCSetShooting writes in SF2 (no map symbol). */
extern int32_t gNPCShooting;

int32_t NPCDebugGetNoDamageFlag(void)
{
    return gNPCShooting == 0;
}