/* doShootingLogic: ported from SF2 src/recovered/sf2_sweep_round3.c (doShootingLogic, SF2 0x8007BCB0, 1432 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin; SF3 shifts the character-info fields +0x18 (0xCC/0xD8/0xE0/0x204) and +0x38 (0x548-0x54C) and renumbers the weapon ids (0x13-0x17, 0x1C). Name from the existing SF3 linker label. */
#include "sf2/recovered.h"

/* Called by NPCShoot as doShootingLogic(npc, 0). Checks the NPC's weapon, AI
 * state and target, then may call npcRequestKneelRelease and stores a
 * randomised count, scaled by the weapon's ammo class, in its AI state. */
void doShootingLogic(uint8_t *gobj, int32_t arg1)
{
#define NPC_WEAPON(g) ({ int32_t w_; if ((g) == gPlayerInfo || (g) == sf_gPlayer2Info) { w_ = *(int32_t *)(*(uint8_t **)((g) + 0x20) + 0xE4); } else { w_ = *(uint16_t *)(gameObjectsInfo + *(int16_t *)((g) + 2) * 0x4C + 0x24) & 0x3F; } w_; })
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t npcPos[];
    extern int32_t gWeaponPickupAmmo[][9];
    extern void npcRequestKneelRelease(uint8_t *gobj);
    extern int rand(void);
    uint8_t *ai;
    uint8_t *target;
    uint8_t *other;
    int32_t *frame;
    int32_t kneel;
    int32_t flag;
    uint8_t *state;
    int32_t bit;
    uint32_t *bits;
    int16_t index;
    int32_t pos[3];
    int32_t dist;

    ai = *(uint8_t **)(gobj + 0x1C);
    state = *(uint8_t **)(ai + 8);
    flag = 0;
    if (**(int16_t **)(gobj + 0x14) < 0) return;
    if (((struct { uint8_t pad[0x26]; uint16_t n : 5; } *)state)->n > 0) return;
    if (*(int32_t *)(state + 0x30) != 0) return;
    if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) <= 0) return;
    if (NPC_WEAPON(gobj) == 0) return;
    if (NPC_WEAPON(gobj) == 0x1F) return;
    if (NPC_WEAPON(gobj) == 0x20) return;
    if ((*(int32_t *)(ai + 0xC) & 0xF) == 1) return;
    if (*(int16_t *)(ai + 0xE) < 0x140
        && (**(int16_t **)(gobj + 0x14) == *(int16_t *)(gPlayerInfo + 2)
            || (gMultiPlayerFlag != 0 && **(int16_t **)(gobj + 0x14) == *(int16_t *)(sf_gPlayer2Info + 2)))
        && (**(int32_t **)(gobj + 0x14) & 0x20000)) {
        flag = 1;
        state[0x38] = 0;
    } else if (state[0x38] == 0) {
        if ((uint32_t)((*(int32_t *)(ai + 0xC) & 0xF) - 2) < 2) {
            flag = 1;
        } else if ((*(int32_t *)ai & 0x40) && *(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) > 0) {
            if (*(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x18) + 8) > 0) {
                flag = 1;
            }
        } else {
            index = *(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x42);
            if (index >= 0 && (**(int32_t **)(gobj + 0x14) & 0x80000)) {
                other = (uint8_t *)gGobjArray[index];
                if (*(int16_t *)(*(uint8_t **)(other + 0x18) + 8) > 0 && *(int32_t *)(other + 0x1C) == 0) {
                    frame = *(int32_t **)(*(uint8_t **)(other + 8) + 0xC);
                    pos[0] = frame[5];
                    pos[1] = frame[6];
                    pos[2] = frame[7];
                    pos[1] = -pos[1];
                    EGSGeometry_GetFuzzyDistancePoint2Point(npcPos, pos, &dist);
                    if (dist > 0x280) {
                        flag = 1;
                    }
                }
            }
        }
    }
    if (flag == 0) return;
    {
        int32_t ammo = gWeaponPickupAmmo[NPC_WEAPON(gobj)][1] & 7;
        kneel = 3;
        if (!ammo) {
            kneel = 1;
        }
    }
    bits = *(uint32_t **)(gobj + 0x10);
    bit = 6;
    if ((uint32_t)bits & 3) {
        bit = ((uint32_t)bits & 3) * 8 + 6;
        bits = (uint32_t *)((uint32_t)bits & ~3);
    }
    index = bit >> 5;
    bit &= 0x1F;
    {
        uint32_t m_ = 1 << bit;
        if (!(bits[index] & m_)) {
            npcRequestKneelRelease(gobj);
        }
    }
    *(uint32_t *)(state + 0x24) = (*(uint32_t *)(state + 0x24) & 0xFFE0FFFF) | ((kneel * ((rand() & 3) + 1)) << 16);
    if (NPC_WEAPON(gobj) == 0x1B) {
        *(uint32_t *)(state + 0x24) = (*(uint32_t *)(state + 0x24) & 0xFFE0FFFF) | 0x10000;
    }
#undef NPC_WEAPON
}
