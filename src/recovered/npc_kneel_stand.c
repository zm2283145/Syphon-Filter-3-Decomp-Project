/* NPCKneel / NPCStand: names from the SF2 prototype SYPHON.MAP (same 68-byte sizes, adjacent pair after
 * NPCPathDeltaToAction). Ask the NPC to kneel / stand up; when the request is refused the movement speed halfword
 * at +40 of the NPC's movement record (npc+28 -> +8) is cleared. Field meanings are guesses. */
#include <stdint.h>
extern int npcRequestKneel(uint8_t *npc);
extern int npcRequestKneelRelease(uint8_t *npc);

void NPCKneel(uint8_t *npc)
{
    if (npcRequestKneel(npc) == 0)
        *(int16_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 40) = 0;
}

void NPCStand(uint8_t *npc)
{
    if (npcRequestKneelRelease(npc) == 0)
        *(int16_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 40) = 0;
}
