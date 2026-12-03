#include "sf3/recovered.h"

/* NPCKillParachuter: SYPHON.MAP name by position (between NPCFlashlightToggle and NPCRadio); SF2 references CASRequestAction / NPCRadarRemove kept, SF3 body extended; gParachuteGroundY (0x80137C3C) is an authored name. */

/* NPCKillParachuter: SYPHON.MAP name by position (between NPCFlashlightToggle and NPCRadio; SF2 references
 * CASRequestAction and NPCRadarRemove kept). SF3 adds a scream when the parachuter is still more than 960 units
 * above the level's ground height (gParachuteGroundY, 0x80137C3C, GUESSED name), the kill credit to the attacker
 * and the collision-box removal. */
typedef struct SfKillVec { int32_t x, y, z; } SfKillVec;

extern int32_t gParachuteGroundY;
extern void NPCShortScream(int32_t id, int32_t kind);
extern void DamageDestroyImmediately(int32_t attacker, int32_t index);
extern void CASRequestAction(int id, int action);
extern void NPCRadarRemove(int32_t id);

void NPCKillParachuter(uint8_t *gobj, uint8_t *attacker)
{
    SfKillVec pos;
    int32_t *m = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);

    pos.x = m[5];
    pos.y = m[6];
    pos.z = m[7];
    pos.y = -pos.y;
    if (pos.y - gParachuteGroundY >= 961) {
        NPCShortScream(*(int16_t *)(gobj + 2), 2);
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) |= 0x400000;
    }
    DamageDestroyImmediately(attacker ? *(int16_t *)(attacker + 2) : -1, *(int16_t *)(gobj + 2));
    CASRequestAction(*(int16_t *)(gobj + 2), 115);
    CASRequestAction(*(int16_t *)(gobj + 2), 89);
    (*(uint8_t **)(gobj + 12))[258] = 5;
    NPCRadarRemove(*(int16_t *)(gobj + 2));
    if (**(uint32_t **)(gobj + 28) & 0x8000) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        **(uint32_t **)(gobj + 28) &= ~0x8000;
    }
}