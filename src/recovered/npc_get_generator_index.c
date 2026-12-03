#include "sf3/recovered.h"

/* generatorSlotID and genData are SF2 prototype SYPHON.MAP names; genData
 * holds 4-byte per-NPC records whose first byte is the generator index.
 * gGobjArrayFar aliases gGobjArray with an incomplete type so it keeps
 * absolute addressing while generatorSlotID stays GP-relative. */
extern SfAddress *gGobjArrayFar[];
extern int16_t generatorSlotID;
extern uint8_t genData[];

int32_t NPCGetGeneratorIndex(int32_t npc)
{
    int32_t index = -1;
    if (**(uint32_t **)(gGobjArrayFar[0][npc] + 0x1c) & 4)
        index = genData[(npc - generatorSlotID) * 4];
    return index;
}