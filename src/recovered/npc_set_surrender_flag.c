#include "sf3/recovered.h"

/* NPCSetSurrenderFlag: name from the SF2 prototype SYPHON.MAP (positional after NPCSurrender).
 * Sets or clears an NPC's surrender flag (AI flags 0x100000); when it clears it on an armed NPC
 * (0x80) the NPC re-inits its CAS for its weapon class and requests action 87. Field and struct
 * names are guesses. */
typedef struct { uint16_t pad[18]; uint16_t weapon; uint8_t rest[38]; } NpcObjectInfo76;
typedef struct { int32_t pad0; uint32_t low : 27; uint32_t casClass : 3; uint32_t high : 2; uint8_t rest[28]; } WeaponSpriteInfo;

extern WeaponSpriteInfo gWeaponSpriteInfo[];
extern void NPCSurrender(uint8_t *npc);
extern void PlayerCASInit(uint8_t *gobj, int casClass);
extern void CASRequestAction(int id, int action);

void NPCSetSurrenderFlag(int id, int surrender)
{
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern NpcObjectInfo76 *gameObjectsInfo_l __asm__("gameObjectsInfo");
    uint8_t *npc = gGobjArray_l[id];
    uint32_t *ai;

    if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) <= 0)
        return;
    ai = *(uint32_t **)(npc + 28);
    if (surrender) {
        if (ai[0] & 0x80) {
            ai[0] &= ~0x100000;
            NPCSurrender(npc);
        }
        ai[0] |= 0x100000;
    } else if (ai[0] & 0x100000) {
        if (ai[0] & 0x80) {
            PlayerCASInit(npc, gWeaponSpriteInfo[gameObjectsInfo_l[*(int16_t *)(npc + 2)].weapon & 0x3f].casClass);
            CASRequestAction(*(int16_t *)(npc + 2), 87);
        }
        ai[0] &= ~0x100000;
    }
}
