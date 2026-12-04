/* NPCGetVisibilityDistance: name by position from the SF2 prototype SYPHON.MAP. Distance at which an NPC can see the
 * player: script overrides first, otherwise derived from the level visibility range (gNPCVisibilityRange is a guessed
 * name), clamped to 2560 when not in combat. ObjectNightVisionGetState is called for its side effect. */
#include <stdint.h>
extern int32_t npcCluelessVisibilityOverride;
extern int32_t npcCombatVisibilityOverride;
extern int32_t gNPCVisibilityRange;
extern void ObjectNightVisionGetState(int mode);

int NPCGetVisibilityDistance(int combat)
{
    int dist, x;

    ObjectNightVisionGetState(combat);
    if (combat == 0) {
        if (npcCluelessVisibilityOverride > 0)
            dist = npcCluelessVisibilityOverride;
        else
            { x = ((gNPCVisibilityRange - 160) * 6 >> 4) + 160; dist = gNPCVisibilityRange - x; }
        if (dist > 2560)
            dist = 2560;
    } else {
        if (npcCombatVisibilityOverride > 0)
            dist = npcCombatVisibilityOverride;
        else
            dist = gNPCVisibilityRange - 160;
    }
    return dist;
}


