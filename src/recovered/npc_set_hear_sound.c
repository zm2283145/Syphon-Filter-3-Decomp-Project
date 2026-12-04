#include "sf3/recovered.h"

/* NPCSetHearSound: name from the SF2 prototype SYPHON.MAP (positional between NPCDamaged and
 * NPCSound). SF3 adds a weapon 29-30 (or level 15 with object kind 99) special case that marks the sound type 4 with a
 * 20-tick hold. Field names are guesses. */
typedef struct { uint32_t low : 4; uint32_t heard : 4; } NpcHearBits;
typedef struct { uint8_t pad[74]; int16_t kind; } NpcObjectInfo76;

void NPCSetHearSound(uint8_t *npc, int sound)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern int16_t gSysInfo[];
    extern NpcObjectInfo76 *gameObjectsInfo_l __asm__("gameObjectsInfo");
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int8_t hold = *(int8_t *)(state + 57);
    int weapon;

    if (hold > 0)
        return;
    weapon = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0].gobj + 32) + 228);
    if (sound == 5 && hold == 0 && ((uint32_t)(weapon - 29) < 2 || (gSysInfo[0] == 15
        && gameObjectsInfo_l[*(int16_t *)(npc + 2)].kind == 99))) {
        *(int8_t *)(state + 57) = 20;
        ((NpcHearBits *)(state + 36))->heard = 4;
        return;
    }
    ((NpcHearBits *)(state + 36))->heard = sound;
    *(uint32_t *)(ai + 4) |= 0x200000;
}
