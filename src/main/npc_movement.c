/* SF3 unit: npc_radar_remove | NPCRadarRemove */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcradar_remove.c; names from the SF2 SYPHON.MAP. */

void NPCRadarRemove(int id)
{
    extern void ObjectRadarRemove(int);
    extern void ObjectTurnOffString(SfAddress);
    SfAddress gobj = gGobjArray[id];
    unsigned int *npc = *(unsigned int **)(gobj + 0x1c);
    if (npc && (npc[1] & 0x20000)) {
        npc[1] &= ~0x20000;
        ObjectRadarRemove(id);
        if (*(unsigned char *)(gobj + 0x27) & 0x40)
            ObjectTurnOffString(gobj);
    }
}

/* SF3 unit: npc_set_los_first_seen | NPCSetLOSFirstSeen */
#include "sf3/recovered.h"

extern int gNpcAllOnRadarFlag;

void NPCSetLOSFirstSeen(uint8_t *npc, int seen)
{
    struct npcflags { unsigned int pad : 19; unsigned int first_seen : 1; };
    extern void NPCRadarAdd(int);
    extern void NPCRecordPlayerSighting(uint8_t *);
    extern void NPCRadarRemove(int);
    if ((*(struct npcflags **)(npc + 20))->first_seen != seen) {
        if (!gNpcAllOnRadarFlag) {
            if (seen) {
                if (*(short *)(*(uint8_t **)(npc + 24) + 8) > 0) {
                    NPCRadarAdd(*(short *)(npc + 2));
                    NPCRecordPlayerSighting(npc);
                }
            } else {
                NPCRadarRemove(*(short *)(npc + 2));
            }
        }
        (*(struct npcflags **)(npc + 20))->first_seen = seen;
    } else if (!seen) {
        if (*(int *)(*(uint8_t **)(npc + 28) + 4) & 0x20000)
            NPCRadarRemove(*(short *)(npc + 2));
    }
}

/* SF3 unit: do_shooting_logic | doShootingLogic */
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

/* SF3 unit: npc_shoot | NPCShoot */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npcshoot.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void NPCShoot(char *npc)
{
    extern void doShootingLogic(char *, int);
    if (**(int **)(npc + 0x1c) & 0x40)
        doShootingLogic(npc, 0);
}

/* SF3 unit: get_point_action_link | getPointActionLink */
/* getPointActionLink: name from the SF2 prototype SYPHON.MAP (SF3 retries with 0,0 when the first lookup fails). */
#include <stdint.h>
extern int npcFindPathPointLink(int npc, int point, int a, int b);
void getPointActionLink(int npc, uint8_t *action)
{
    if (npcFindPathPointLink(npc, *(uint8_t *)(*(uint8_t **)(action + 0x1c) + 0x12), 2, 2) < 0) {
        npcFindPathPointLink(npc, *(uint8_t *)(*(uint8_t **)(action + 0x1c) + 0x12), 0, 0);
    }
}

/* SF3 unit: npc_path_delta | NPCDeltaToPathPoint NPCPathDeltaToAction */
#include "sf3/recovered.h"

int32_t NPCDeltaToPathPoint(const uint8_t *path, const uint8_t *object,
                            uint32_t index, uint32_t *output)
{
    register const uint8_t *point __asm__("$2") =
        (const uint8_t *)(index * 12 + (uintptr_t)path);
    const uint32_t *position =
        (const uint32_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    uint32_t delta[3];

    __asm__ volatile ("" : "+r" (point));
    delta[0] = *(const int16_t *)(point + 0) - position[0];
    delta[1] = 0;
    delta[2] = *(const int16_t *)(point + 4) - position[2];
    return GTEMath_VectorNormal(delta, output);
}

int32_t NPCPathDeltaToAction(uint32_t unused, const uint8_t *object,
                             const uint32_t *target, uint32_t *output)
{
    const uint32_t *position =
        (const uint32_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    uint32_t delta[3];

    delta[0] = target[0] - position[0];
    delta[1] = 0;
    delta[2] = target[2] - position[2];
    return GTEMath_VectorNormal(delta, output);
}

/* SF3 unit: npc_kneel_stand | NPCKneel NPCStand */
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

/* SF3 unit: npc_switch | NPCSwitch */
/* NPCSwitch: names from the SF2 prototype SYPHON.MAP (0x80078A38). */
#include <stdint.h>
#include <stddef.h>

extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern void MovementGobjSetOrientationXZ(uint8_t *gobj, uint8_t *dir, int flags);
extern void CASRequestAction(short id, int action);
extern void SysPostMessage(int msg, int kind, short from, int to, int a, int b, int c, int d);

void NPCSwitch(uint8_t *gobj)
{
    int target = *(int32_t *)(gameObjectsInfo + *(short *)(gobj + 2) * 76 + 48);
    uint8_t *other = gGobjArray[target];

    if (other != NULL && !(other[1] & 0x80)) {
        MovementGobjSetOrientationXZ(gobj, *(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 16, 0);
        CASRequestAction(*(short *)(gobj + 2), 47);
        SysPostMessage(18, 3, *(short *)(gobj + 2), target, 0, 0, 0, 0);
    }
}


/* SF3 unit: npc_open_door | NPCOpenDoor */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcopen_door.c; names from the SF2 SYPHON.MAP. */

void NPCOpenDoor(short *npc)
{
    extern void MovementGobjSetOrientationXZ(short *, char *, int);
    extern void CASRequestAction(int, int);
    int door = *(int *)(gameObjectsInfo + npc[1] * 76 + 0x30);
    unsigned char *gobj = (unsigned char *)gGobjArray[door];
    if (gobj && !(gobj[0] & 0x20)) {
        MovementGobjSetOrientationXZ(npc, *(char **)(*(char **)(npc + 14) + 8) + 16, 0);
        CASRequestAction(npc[1], 48);
    }
}

/* SF3 unit: npc_open_door_message | NPCOpenDoorMessage */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcopen_door_message.c; names from the SF2 SYPHON.MAP. */

void NPCOpenDoorMessage(short *npc)
{
    int door = *(int *)(gameObjectsInfo + npc[1] * 76 + 0x30);
    unsigned char *gobj = (unsigned char *)gGobjArray[door];
    if (gobj && !(gobj[0] & 0x20))
        SysPostMessage(22, 3, npc[1], door, 0, 0, 0, 0);
}

/* SF3 unit: npc_find_grenade | npcFindGrenade */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npc_find_grenade.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

unsigned char *npcFindGrenade(short *npc)
{
    extern short npcGrenadeThrowerID[4];
    extern unsigned char *gNPCGrenadeGobj[];
    unsigned char *found = 0;
    int i;
    for (i = 0; i < 3; i++) {
        unsigned char *grenade = gNPCGrenadeGobj[i];
        if (npc[1] == npcGrenadeThrowerID[grenade[0x25]]) {
            found = grenade;
            break;
        }
    }
    return found;
}

/* SF3 unit: npc_reserve_grenade | npcReserveGrenade */
#include "sf3/recovered.h"

/* npcReserveGrenade: name from the SF2 shape twin; ported unchanged from SF2 src/recovered/sf2_npc_reserve_grenade.c.
 * Calls the matched SF3 npcFindGrenade and claims a gNPCGrenadeGobj slot in npcGrenadeThrowerID. */

uint8_t *npcReserveGrenade(uint8_t *npc)
{
    extern int16_t npcGrenadeThrowerID[4];
    extern uint8_t *gNPCGrenadeGobj[3];
    extern uint8_t *npcFindGrenade(uint8_t *npc);
    extern SfAddress *gGobjArray_far[];
    /* _far aliases: incomplete array types keep retail's absolute LUI addressing. */
    extern int16_t npcGrenadeThrowerID_far[];
    uint8_t *grenade;
    uint8_t *slot;
    uint8_t *other;
    uint8_t *gobj;
    int i;

    grenade = npcFindGrenade(npc);
    if (grenade == 0) {
        for (i = 0; i < 3; i++) {
            slot = gNPCGrenadeGobj[i];
            if (npcGrenadeThrowerID[slot[0x25]] < 0 && slot[0] != 0) {
                grenade = slot;
                break;
            }
        }
        if (grenade == 0) {
            for (i = 0; i < 3; i++) {
                int16_t id;

                other = gNPCGrenadeGobj[i];
                id = npcGrenadeThrowerID[other[0x25]];
                if (id < 0) {
                    grenade = other;
                    break;
                }
                gobj = (uint8_t *)gGobjArray_far[0][id];
                if (!(**(uint32_t **)(gobj + 0x1c) & 0x80) || *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) <= 0) {
                    grenade = other;
                    break;
                }
            }
        }
        if (grenade != 0) {
            npcGrenadeThrowerID_far[grenade[0x25]] = *(int16_t *)(npc + 2);
            grenade[0] = 1;
        }
    }
    return grenade;
}
/* SF3 unit: npc_free_grenade | npcFreeGrenade */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npc_free_grenade.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void npcFreeGrenade(int npc)
{
    extern unsigned char *npcFindGrenade(int);
    extern short npcGrenadeThrowerID[];
    unsigned char *grenade = npcFindGrenade(npc);
    if (grenade)
        npcGrenadeThrowerID[grenade[0x25]] = -1;
}

/* SF3 unit: npc_get_grenade_link | NPCGetGrenadeLink */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcget_grenade_link.c; names from the SF2 SYPHON.MAP. */

int NPCGetGrenadeLink(uint8_t *npc)
{
    struct point { short x, y, z; unsigned short flags; signed char links[3]; char pad; };
    struct vec4 { int x, y, z, w; };
    extern struct point *pathInfo;
    extern struct vec4 pcPos;
    uint8_t *ai = *(uint8_t **)(npc + 28);
    int result = -1;
    int i;
    for (i = 0; i < 3; i++) {
        int link = i[pathInfo[ai[18]].links];
        if (link >= 0 && ((pathInfo[link].flags & 0xf00) >> 8) == 1) {
            struct vec4 v;
            int dist;
            v.x = pathInfo[link].x;
            v.y = pathInfo[link].y;
            v.z = pathInfo[link].z;
            EGSGeometry_GetFuzzyDistancePoint2Point((const int32_t *)&pcPos, (const int32_t *)&v, (void *)&dist);
            if (dist < 768) {
                result = link;
                break;
            }
        }
    }
    return result;
}

/* SF3 unit: npcpoint_action_throw_grenade | NPCPointActionThrowGrenade */
#include "sf3/recovered.h"

/* NPCPointActionThrowGrenade: SF2 SYPHON.MAP name by position (NPCThrowGrenade, NPCPointActionThrowGrenade; 612 bytes
 * in both games). Point action: when the NPC holds a ready grenade, has no fire delay pending and state bit 24 is
 * clear, it throws the grenade at the player position (pcPos; height from the player's model when below the
 * threshold) if it has a grenade link and is far enough (+14 >= 640): faces the action point, aims, requests CAS
 * action 116, stamps the action time, marks the player as seen and sets the next fire delay. Otherwise it switches
 * back to its stored weapon (+24) and clears the action timer. */
void NPCPointActionThrowGrenade(uint8_t *npc)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info; /* name is a guess (second player info pointer) */
    extern int32_t gExeTickFar[] __asm__("gExeTick");
    extern int32_t pcPos[];
    extern uint8_t *npcFindGrenade(uint8_t *npc);
    extern int32_t NPCGetGrenadeLink(uint8_t *npc);
    extern void NPCChangeWeapon(int32_t id, int32_t weapon);
    extern void npcSetGrenadeDestination(uint8_t *grenade, int32_t *dest, int32_t flag);
    extern void NPCSetLOSFirstSeen(uint8_t *npc, int32_t flag);
    extern int32_t WeaponGetPlayerFireRate(int32_t weapon);
    extern void MovementGobjSetOrientationXZ_l(uint8_t *gobj, int32_t *dir, int flag) __asm__("MovementGobjSetOrientationXZ");
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    uint8_t *grenade = npcFindGrenade(npc);
    int32_t dest[3];
    int32_t weapon;
    int32_t rate;

    if (grenade == NULL || !grenade[0] || state[56])
        return;
    if (BIT_ARRAY_TEST(*(uint8_t **)(npc + 16), 24))
        return;
    if (NPCGetGrenadeLink(npc) >= 0 && *(int16_t *)(ai + 14) >= 640) {
        MovementGobjSetOrientationXZ_l(npc, (int32_t *)(state + 16), 0);
        *(int32_t *)(grenade + 4) = 31;
        dest[0] = pcPos[0];
        dest[2] = pcPos[2];
        if (dest[1] < pcPos[5])
            dest[1] = *(int16_t *)(*(uint8_t **)(gPlayerInfo + 12) + 266);
        else
            dest[1] = pcPos[1];
        npcSetGrenadeDestination(grenade, dest, 0);
        CASRequestAction(*(int16_t *)(npc + 2), 116);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 28) = gExeTickFar[0];
        NPCSetLOSFirstSeen(npc, 1);
        if (npc == gPlayerInfo || npc == gPlayer2Info)
            weapon = *(int32_t *)(*(uint8_t **)(npc + 32) + 228);
        else
            weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(npc + 2) * 76 + 36) & 0x3F;
        rate = WeaponGetPlayerFireRate(weapon);
        state[56] = rate + 20 + (rand() & 0x1F);
        *(int32_t *)(state + 36) &= ~0x1F0000;
        *(int32_t *)(ai + 4) &= ~0x800;
        return;
    }
    NPCChangeWeapon(*(int16_t *)(npc + 2), ai[24]);
    *(int16_t *)(state + 40) = 0;
}
/* SF3 unit: npcroll_toward_path | NPCRollTowardPath */
#include "sf2/recovered.h"

void NPCRollTowardPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern short pointActionMoveMode;
    extern int getPointActionLink(uint8_t *, uint8_t *);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int, int, int);
    extern void CASRequestAction(int, int);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int link;
    struct bits { unsigned int pad : 16; unsigned int flags : 5; };
    if (*(short *)(state + 40) == 32766) {
        link = getPointActionLink(pathInfo, npc);
        NPCDeltaToPathPoint(pathInfo, npc, link, (uint32_t *)(state + 16));
        npcMovementGobjSetPathEndPoints(npc, ai[18], link, 0);
        *(short *)(state + 40) = 32767;
        ai[20] = link | 0x80;
        *(int *)ai |= 0x400;
        pointActionMoveMode = 6;
        ((struct bits *)(state + 36))->flags = 0;
    } else if (!(*(int *)ai & 0x400)) {
        if (ai[20] & 0x80) {
            CASRequestAction(*(short *)(npc + 2), 46);
            ai[20] &= 0x7f;
        } else {
            *(short *)(state + 40) = 0;
        }
    }
}




/* SF3 unit: npcroll_away_from_path | NPCRollAwayFromPath */
#include "sf2/recovered.h"

void NPCRollAwayFromPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern short pointActionMoveMode;
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int, int, int);
    extern void CASRequestAction(int, int);
    struct bits { unsigned int pad : 16; unsigned int flags : 5; };
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);

    if (*(short *)(state + 40) == 32766) {
        NPCDeltaToPathPoint(pathInfo, npc, ai[18], (uint32_t *)(state + 16));
        npcMovementGobjSetPathEndPoints(npc, ai[20], ai[18], 0);
        *(short *)(state + 40) = 32767;
        *(int *)ai |= 0x400;
        pointActionMoveMode = 6;
        ((struct bits *)(state + 36))->flags = 0;
    } else if (!(*(int *)ai & 0x400)) {
        /* Bit-array test written in place (macro form): the bits pointer
           is loaded once and masked in its own register. */
        uint32_t *bits = *(uint32_t **)(npc + 16);
        int32_t index = 10;
        int32_t word;
        uint32_t mask;
        uint32_t tag;

        pointActionMoveMode = 6;
        tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        if (!(bits[word] & mask)) {
            if (ai[20] != ai[18]) {
                ai[20] = ai[18];
                CASRequestAction(*(short *)(npc + 2), 46);
            } else {
                *(short *)(state + 40) = 0;
            }
        }
    }
}


/* SF3 unit: npc_navigate_action_path | NPCNavigateActionPath */
#include "sf3/recovered.h"

void NPCNavigateActionPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern PathPt *pathInfo;
    extern void GTEMath_VectorNormal_l(int32_t *in, int32_t *out) __asm__("GTEMath_VectorNormal");
    uint8_t *npc = *(uint8_t **)(obj + 28);
    uint8_t *move = *(uint8_t **)(npc + 8);
    int32_t target[4];
    int32_t pos[4];
    int32_t dir[4];
    int32_t vel[4];

    target[0] = pathInfo[npc[20]].x;
    target[1] = pathInfo[npc[20]].y;
    target[2] = pathInfo[npc[20]].z;
    vel[0] = *(int32_t *)(*(uint8_t **)(obj + 12) + 80) / 4096;
    vel[1] = *(int32_t *)(*(uint8_t **)(obj + 12) + 84) / 4096;
    vel[2] = *(int32_t *)(*(uint8_t **)(obj + 12) + 88) / 4096;
    pos[0] = *(int32_t *)(*(uint8_t **)(obj + 12) + 64) + vel[0];
    pos[1] = *(int32_t *)(*(uint8_t **)(obj + 12) + 68) + vel[1];
    pos[2] = *(int32_t *)(*(uint8_t **)(obj + 12) + 72) + vel[2];
    dir[0] = target[0] - pos[0];
    dir[1] = 0;
    dir[2] = target[2] - pos[2];
    GTEMath_VectorNormal_l(dir, dir);
    if (*(int32_t *)(move + 16) * dir[0] + *(int32_t *)(move + 24) * dir[2] <= 0) {
        *(int16_t *)(move + 40) = 0;
    }
}

/* SF3 unit: npc_walk_to_point | NPCWalkToPoint */
/* NPCWalkToPoint: name and globals from the SF2 prototype SYPHON.MAP (NPCWalkToPoint 0x80079938). */
#include <stdint.h>

extern int32_t pathInfo;
extern short pointActionMoveMode;
extern void NPCDeltaToPathPoint(int32_t path, uint8_t *gobj, int point, uint8_t *out);
extern void NPCNavigateActionPath(uint8_t *gobj);

void NPCWalkToPoint(uint8_t *gobj)
{
    uint8_t *brain = *(uint8_t **)(gobj + 28);
    uint8_t *info = *(uint8_t **)(brain + 8);

    if (*(short *)(info + 40) == 0x7FFE) {
        int32_t flags;
        NPCDeltaToPathPoint(pathInfo, gobj, brain[18], info + 16);
        *(short *)(info + 40) = 0x7FFF;
        flags = *(int32_t *)brain;
        pointActionMoveMode = 6;
        *(int32_t *)brain = flags | 0x400;
    } else if (!(*(int32_t *)brain & 0x400)) {
        info[53] = 7;
        NPCNavigateActionPath(gobj);
    }
}




/* SF3 unit: npc_force_reload | npcForceReload */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npc_force_reload.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void npcForceReload(short *npc)
{
    extern void CASRequestAction(int, int);
    if (*(int *)(*(char **)(*(char **)(npc + 6) + 0x158) + 0x38) == 6) {
        *(int *)(*(char **)(*(char **)(npc + 14) + 8) + 0x30) = 62;
        *(*(char **)(*(char **)(npc + 14) + 8) + 0x34) = 20;
        CASRequestAction(npc[1], 62);
    }
}

/* SF3 unit: npc_strafe_toward_path | NPCStrafeTowardPath */
#include "sf3/recovered.h"

/* NPCStrafeTowardPath: SF2 SYPHON.MAP name by position (276 bytes in both games). Point-action step that strafes an
 * NPC toward its path: on the first call (state +40 == 32766) takes the point-action link as current and target path
 * point (remembering the previous one at +60), marks the state started (32767), sets move mode 6, the path delta and
 * end points, and pauses the AI's own navigation (flag 0x400); afterwards keeps navigating (move mode 8) unless paused.
 * Always sets the 0x1F0000 movement bits (+36) and clears +56. */
void NPCStrafeTowardPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern int32_t getPointActionLink(uint8_t *path, uint8_t *npc);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *npc, int32_t from, int32_t to, int32_t flag);
    extern void NPCNavigateActionPath(uint8_t *npc);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *st = *(uint8_t **)(ai + 8);
    int32_t link;

    if (*(int16_t *)(st + 40) == 32766) {
        link = getPointActionLink(pathInfo, npc);
        st[60] = ai[18];
        ai[20] = ai[18] = link;
        ((int16_t *)st)[20] = 32767;
        pointActionMoveMode = 6;
        NPCDeltaToPathPoint(pathInfo, npc, link, (uint32_t *)(st + 16));
        npcMovementGobjSetPathEndPoints(npc, st[60], link, 0);
        ((int16_t *)st)[20] = 32767;
        {
            uint32_t flags = *(uint32_t *)ai;
            pointActionMoveMode = 6;
            *(uint32_t *)ai = flags | 0x400;
        }
    } else if (!(*(uint32_t *)ai & 0x400)) {
        pointActionMoveMode = 8;
        NPCNavigateActionPath(npc);
    }
    *(uint32_t *)(st + 36) |= 0x1F0000;
    st[56] = 0;
}
/* SF3 unit: npc_strafe_away_from_path | NPCStrafeAwayFromPath */
#include "sf3/recovered.h"

void NPCStrafeAwayFromPath(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int, int, int);
    extern void NPCNavigateActionPath(uint8_t *);
    extern void npcForceReload(uint8_t *);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int32_t flags;

    if (*(int16_t *)(state + 40) == 32766) {
        ai[20] = state[60];
        state[60] = ai[18];
        ai[18] = ai[20];
        NPCDeltaToPathPoint(pathInfo, npc, ai[18], (uint32_t *)(state + 16));
        npcMovementGobjSetPathEndPoints(npc, state[60], ai[18], 0);
        *(int16_t *)(state + 40) = 32767;
        *(int32_t *)ai |= 0x400;
        flags = *(int32_t *)(state + 36);
        pointActionMoveMode = 8;
        state[56] = 0;
        flags |= 0x1f0000;
        *(int32_t *)(state + 36) = flags;
    } else if (!(*(int32_t *)ai & 0x400)) {
        flags = *(int32_t *)(state + 36);
        state[56] = 0;
        pointActionMoveMode = 8;
        flags |= 0x1f0000;
        *(int32_t *)(state + 36) = flags;
        NPCNavigateActionPath(npc);
        if (*(int16_t *)(state + 40) <= 0) {
            *(int32_t *)(state + 36) &= ~0x1f0000;
            *(int32_t *)(state + 16) = -*(int32_t *)(state + 16);
            *(int32_t *)(state + 24) = -*(int32_t *)(state + 24);
            state[60] = ai[18];
            *(int32_t *)ai |= 0x400;
            npcForceReload(npc);
        }
    }
}
/* SF3 unit: npc_go_to_safe_point | NPCGoToSafePoint */
#include "sf3/recovered.h"

/* NPCGoToSafePoint: SF2 SYPHON.MAP name by position (300 bytes in both games). Point-action step that sends an NPC to
 * a safe point: on the first call (state +40 == 32766) picks the point-action link (none: 255), records it as current
 * and target path point, marks the state started (32767), sets move mode 6 and the path end points; afterwards, unless
 * the AI is paused (flag 0x400), keeps navigating (move mode 8) while a target exists and, once the timer (+40) has run
 * out, requests action 11 (unless already in mode 2) and clears the next point. */
void NPCGoToSafePoint(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern int32_t getPointActionLink(uint8_t *path, uint8_t *npc);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *npc, int32_t from, int32_t to, int32_t flag);
    extern void NPCNavigateActionPath(uint8_t *npc);
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *st = *(uint8_t **)(ai + 8);
    int32_t link;

    if (*(int16_t *)(st + 40) == 32766) {
        link = getPointActionLink(pathInfo, npc);
        if (link == 255)
            return;
        ai[20] = ai[18] = link;
        ((int16_t *)st)[20] = 32767;
        pointActionMoveMode = 6;
        NPCDeltaToPathPoint(pathInfo, npc, link, (uint32_t *)(st + 16));
        npcMovementGobjSetPathEndPoints(npc, st[60], link, 0);
    } else if (!(*(uint32_t *)ai & 0x400)) {
        if (ai[20] != 255) {
            pointActionMoveMode = 8;
            NPCNavigateActionPath(npc);
        }
        if (*(int16_t *)(st + 40) <= 0) {
            if ((*(uint8_t **)(npc + 16))[12] != 2)
                CASRequestAction(*(int16_t *)(npc + 2), 11);
            ai[22] = 255;
        }
    }
}
/* SF3 unit: npc_go_from_safe_point | NPCGoFromSafePoint */
#include "sf3/recovered.h"

void NPCGoFromSafePoint(uint8_t *obj)
{
    extern uint8_t gPlayerInfo[];
    extern uint8_t *pathInfo;
    extern short pointActionMoveMode;
    extern void NPCDeltaToPathPoint_l(uint8_t *path, uint8_t *obj, int point, int32_t *delta) __asm__("NPCDeltaToPathPoint");
    extern void npcMovementGobjSetPathEndPoints_l(uint8_t *, int, int, int) __asm__("npcMovementGobjSetPathEndPoints");
    extern void NPCNavigateActionPath_l(uint8_t *) __asm__("NPCNavigateActionPath");
    uint8_t *npc = *(uint8_t **)(obj + 28);
    uint8_t *move = *(uint8_t **)(npc + 8);

    if (*(short *)(move + 40) == 32766) {
        if (**(int16_t **)(*(uint8_t **)gPlayerInfo + 20) != *(int16_t *)(obj + 2)
            && (*(int32_t *)(gPlayerInfo + 540) == 0 || !((*(uint8_t **)(obj + 8))[8] & 0x40))) {
            if (npc[20] != 255) {
                npc[20] = move[60];
                move[60] = npc[18];
                npc[18] = npc[20];
                pointActionMoveMode = 6;
                NPCDeltaToPathPoint_l(pathInfo, obj, npc[18], (int32_t *)(move + 16));
                npcMovementGobjSetPathEndPoints_l(obj, move[60], npc[18], 0);
            }
            *(short *)(move + 40) = 32767;
            npc[22] = 0;
        } else if (*(int32_t *)(npc + 4) & 0x2000) {
            npc[18] = npc[20];
        }
    } else if (!(*(int32_t *)npc & 0x400)) {
        if (npc[20] != 255) {
            pointActionMoveMode = 8;
            NPCNavigateActionPath_l(obj);
        }
        if (*(short *)(move + 40) <= 0) {
            *(int32_t *)(move + 16) = -*(int32_t *)(move + 16);
            *(int32_t *)(move + 24) = -*(int32_t *)(move + 24);
            move[60] = npc[18];
        }
    }
}

/* SF3 unit: npc_peek_start | NPCPeekStart */
#include "sf3/recovered.h"

/* NPCPeekStart: SYPHON.MAP name. Starts a peek action at the NPC's current path point: picks the peek animation
 * (135, or 136 when the point's action bits are clear), turns the NPC towards the point, requests the animation,
 * sets the walk flags, copies the weapon's class byte (gWeaponInfo +12) into the AI state, flags the NPC and requests
 * CAS action 43. */
void NPCPeekStart(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern void MovementGobjSetOrientationXZ_l(uint8_t *gobj, int32_t *dir, int flag) __asm__("MovementGobjSetOrientationXZ");
    extern uint8_t gWeaponInfo[];
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int32_t *delta;
    int anim;

    if (!(*(uint16_t *)(pathInfo + ai[20] * 12 + 6) & 0xf))
        anim = 136;
    else
        anim = 135;
    *(*(uint8_t **)(npc + 12) + 258) = 4;
    delta = (int32_t *)(state + 16);
    NPCDeltaToPathPoint(pathInfo, npc, ai[20], (uint32_t *)delta);
    MovementGobjSetOrientationXZ_l(npc, delta, 0);
    CASRequestAction(*(short *)(npc + 2), anim);
    *(int32_t *)(state + 36) |= 0x1f0000;
    state[58] = gWeaponInfo[(*(uint16_t *)(gameObjectsInfo + *(short *)(npc + 2) * 76 + 36) & 0x3f) * 36 + 12];
    *(int32_t *)(ai + 4) |= 0x20000001;
    CASRequestAction(*(short *)(npc + 2), 43);
}
/* SF3 unit: npc_peek_stop | NPCPeekStop */
#include "sf3/recovered.h"

/* NPCPeekStop: SYPHON.MAP name. Ends a peek: on the first call (state +40 == 32766) and unless the NPC is flagged
 * (bit 0x20000 of the word at +20), plays the peek-out animation 137, marks the state done and requests CAS action 45;
 * once the animation has finished it reloads when the ammo count (+38, 5 bits) is below 31, clears the walk flags,
 * waits 20 + (10 << rand()%4) ticks and clears the peek flag. */
void NPCPeekStop(uint8_t *npc)
{
    extern void npcForceReload(uint8_t *npc);
    extern void CASRequestAction(int id, int action);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);

    if (*(short *)(state + 40) == 32766) {
        if (!(**(uint32_t **)(npc + 20) & 0x20000)) {
            CASRequestAction(*(short *)(npc + 2), 137);
            *(int32_t *)(state + 48) = 137;
            *(short *)(state + 40) = 32767;
            *(uint32_t *)(ai + 4) &= ~1;
            CASRequestAction(*(short *)(npc + 2), 45);
        }
    } else if (!*(int32_t *)(state + 48)) {
        if (((struct { uint16_t ammo : 5; } *)(state + 38))->ammo < 31)
            npcForceReload(npc);
        *(uint32_t *)(state + 36) &= ~0x1f0000;
        *(*(uint8_t **)(npc + 12) + 258) = 3;
        *(short *)(state + 40) = (10 << (rand() & 3)) + 20;
        *(uint32_t *)(ai + 4) &= ~0x20000000;
    }
}
/* SF3 unit: do_point_action | doPointAction */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_do_point_action.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void doPointAction(short *npc, int index)
{
    extern struct { short action; short pad; void (*callback)(short *); int unused; } NPCActionData[];
    extern void CASRequestAction(int, int);
    if (NPCActionData[index].action)
        CASRequestAction(npc[1], NPCActionData[index].action);
    if (NPCActionData[index].callback)
        NPCActionData[index].callback(npc);
}

/* SF3 unit: sf3_npc_path_mode_action | sf_func_8008022C */
#include "sf3/main_names.h"
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t;

typedef struct { int16_t x, y, z; uint16_t flags; int16_t pad[2]; } PathNode;
typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int16_t s0; uint16_t s2; int16_t s4, s6; int16_t s8; } ActDef;
typedef struct {
    uint8_t pad0[0x10];
    int32_t x10;
    uint8_t pad14[0x20 - 0x14];
    ActDef *act;
    uint32_t f0 : 4;
    uint32_t f4 : 12;
    uint32_t f16 : 5;
    uint32_t f21 : 11;
    uint16_t w28;
} AnimCtl;
typedef struct {
    union {
        int32_t w;
        struct { uint32_t lo : 13; uint32_t b13 : 1; uint32_t hi : 18; } b;
    } flags0;
    int32_t flags4;
    AnimCtl *anim;
    uint32_t mode : 4;
    uint32_t stance : 2;
    uint32_t fC6 : 10;
    int16_t timer;
    int16_t target;
    uint8_t b12;
    uint8_t path;
    uint8_t b14;
    uint8_t b15;
    uint8_t b16;
    uint8_t b17;
    uint8_t b18;
} NpcAI;
typedef struct { uint8_t pad[0x154]; int32_t w154; } P0C;
typedef struct { int32_t target : 16; uint32_t f16 : 1; uint32_t f17 : 1; uint32_t f18 : 14; uint8_t pad[0x3E - 4]; int16_t s3E; } P14;
typedef struct { uint8_t pad[8]; int16_t s8; } P18;
typedef struct { int32_t pad[5]; int32_t x, y, z; } Frame;
typedef struct { uint8_t pad[8]; uint8_t b8; uint8_t pad9[3]; Frame *frame; } P8;
typedef struct {
    uint8_t b0, b1;
    int16_t idx;
    int32_t w4;
    P8 *p8;
    P0C *p0C;
    uint8_t pad10[4];
    P14 *p14;
    P18 *p18;
    NpcAI *ai;
} Obj;
typedef struct { uint8_t pad[0x24]; uint16_t type : 6; uint16_t rest : 10; uint8_t pad26[0x4C - 0x26]; } Ent;
typedef struct { Obj *obj; uint8_t pad[0x594 - 4]; } Plr;

extern Plr D_8012D79C[2];
extern Ent *D_80121BFC;
extern Obj **D_80121C00;
extern int16_t D_801225E0;
extern int32_t D_8012D9B8;
extern int16_t D_8012246C;
extern ActDef D_80117BF0, D_80117C24, D_80117C74, D_80117CA8, D_80117CD0, D_80117CE4, D_80117D0C, D_80117D2C, D_80117D54;
extern VECTOR D_80137C38, D_80137C48;

int32_t func_8007C664(PathNode *path, int32_t node, int32_t a, int32_t b);
void func_8007B83C(Obj *obj);
void func_8007C408(Obj *obj);
int32_t func_8007EF84(Obj *obj);
int32_t func_8007EB8C(Obj *obj);
int32_t func_8007EBEC(Obj *obj);
void func_8007E8B8(PathNode *path, Obj *obj, VECTOR *v, int32_t *out);
void func_80027D88(VECTOR *a, VECTOR *b, int32_t *out);
int32_t func_8007E7FC(PathNode *path, Obj *obj);
void func_800801B4(Obj *obj, int32_t id);

void NPCApplyPathModeAction(PathNode *path, Obj *obj, int32_t state)
{
    NpcAI *ai;
    AnimCtl *anim;
    ActDef *act;
    int32_t mode;
    int32_t r;
    int32_t t;
    int32_t node;
    int32_t i;
    Frame *f;
    VECTOR v;
    VECTOR *pv;
    VECTOR w;
    int32_t d1;
    int32_t d2;

    ai = obj->ai;
    anim = ai->anim;
    ai->flags0.w |= 0x200;
    mode = path[ai->b12].flags & 0xF;
    act = 0;
    if (!(obj->p0C->w154 & 0x40000))
        return;
    if (mode == 0) {
        if (D_8012D79C[0].obj->p18->s8 <= 0)
            return;
        mode = state;
    }
    if (ai->stance == 0 || mode == state) {
        if (mode == 4) {
            goto case4;
        } else if (mode == 6) {
            r = func_8007C664(path, ai->b12, 2, 2);
            if (r >= 0) {
                ai->b14 = r;
                ai->flags4 |= 0x80000;
            }
            act = &D_80117CD0;
        }
    } else {
        switch (mode) {
        case 1:
            if (D_80121BFC[obj->idx].type == 0 &&
                D_8012D79C[0].obj->p14->target == obj->idx &&
                D_8012D79C[0].obj->p14->s3E >= 0x33) {
                func_8007B83C(obj);
            } else {
                act = &D_80117BF0;
            }
            break;
        case 2:
            if (!(ai->flags0.w & 0x40)) {
                ai->b14 = ai->b12;
                act = &D_80117C24;
            }
            break;
        case 7:
            if (!(ai->flags0.w & 0x40)) {
                ai->b14 = ai->b12;
                func_8007C408(obj);
                act = &D_80117C74;
                if (D_801225E0 < 0)
                    D_801225E0 = obj->idx;
            }
            break;
        case 8:
            if (!(ai->flags0.w & 0x2000000)) {
                ai->flags0.w |= 0x800000;
                if (obj->ai->stance != 0 && (obj->ai->flags0.w & 0x40)) {
                    if (D_8012D79C[0].obj->p14->target == obj->idx ||
                        (D_8012D9B8 != 0 && (obj->p8->b8 & 0x40)))
                        act = &D_80117CA8;
                }
            }
            break;
        case 3:
            if (ai->timer > 0x280 && obj->idx != D_8012246C && func_8007EF84(obj) >= 0 &&
                (func_8007EB8C(obj) != 0 || func_8007EBEC(obj) != 0)) {
                func_8007E8B8(path, obj, &D_80137C38, &anim->x10);
                anim->f16 = 0;
                t = D_80121BFC[obj->idx].type;
                if (t != 0x1F) {
                    ai->b18 = t;
                    D_80121BFC[obj->idx].type = 0x1F;
                }
                act = &D_80117D2C;
            }
            break;
        case 4:
        case4:
            act = &D_80117D0C;
            break;
        case 5:
            act = &D_80117CE4;
            break;
        case 9:
            i = obj->p14->target;
            if (i >= 0 && !obj->p14->f17) {
                f = D_80121C00[i]->p8->frame;
                pv = &v;
                v.vx = f->x;
                v.vy = f->y;
                v.vz = f->z;
                v.vy = -v.vy;
                func_80027D88(pv, &D_80137C48, &d1);
                node = func_8007E7FC(path, obj);
                w.vx = path[node].x;
                w.vy = path[node].y;
                w.vz = path[node].z;
                func_80027D88(pv, &w, &d2);
                if (d2 < d1) {
                    act = &D_80117D54;
                    ai->b14 = node;
                    ai->flags4 |= 0x100000;
                }
            }
            break;
        }
    }
    if (act != 0) {
        anim->act = act;
        ai->flags0.w = (ai->flags0.w | 0x100) & ~0x200;
        anim->f0 = 0;
        anim->w28 = anim->act->s2;
        ai->flags0.b.b13 = anim->act->s8;
        func_800801B4(obj, anim->act->s0);
    }
}

/* SF3 unit: npcrandom_actions | NPCRandomActions */
#include "sf3/recovered.h"

/* NPCRandomActions: SYPHON.MAP name. While the player is in the NPC's sector, counts up the NPC's idle timer and, after
 * 20 ticks, makes an unarmed civilian surrender, or after 60 ticks randomly kneels / stands up. */
void NPCRandomActions(uint8_t *npc)
{
    extern uint8_t gPlayerInfo[];
    extern int rand(void);
    extern unsigned char EGSDisplayHMDInActiveSector(void *hmd, void *frame);
    extern void NPCSurrender(uint8_t *npc);
    extern void npcRequestKneel(uint8_t *npc);
    extern void npcRequestKneelRelease(uint8_t *npc);
    uint8_t *state = *(uint8_t **)(npc + 28);
    uint8_t *ai = *(uint8_t **)(state + 8);

    if (!EGSDisplayHMDInActiveSector(**(void ***)(gPlayerInfo + 248), *(void **)(npc + 8)))
        return;
    if (!(**(uint32_t **)(npc + 20) & 0x80000))
        return;
    if (*(uint32_t *)(*(uint8_t **)(npc + 28) + 4) & 1)
        return;
    if (++ai[59] <= 20)
        return;
    if ((*(uint16_t *)(gameObjectsInfo + *(int16_t *)(npc + 2) * 76 + 36) & 0x3F) == 0 && state[19] == 0) {
        uint32_t *flags = *(uint32_t **)(npc + 28);
        if (*flags & 0x20000)
            return;
        *flags |= 0x20000;
        NPCSurrender(npc);
        return;
    }
    if (ai[59] <= 60)
        return;
    if (**(uint32_t **)(npc + 28) & 0x20000)
        return;
    if (*(uint32_t *)state & 0x100)
        return;
    if (*(uint32_t *)(ai + 36) & 0x1F0000)
        return;
    if ((rand() & 7) < 4) {
        if (*(uint8_t *)(*(uint8_t **)(npc + 16) + 12) == 2)
            npcRequestKneelRelease(npc);
        else
            npcRequestKneel(npc);
    }
    ai[59] = 0;
}
/* SF3 unit: npc_iq | NPCIQ */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Adapted from Claude's SF2 NPCIQ port (MIT, see LICENSE).
 * FORCED: register bindings and empty constraints preserve mask lifetimes,
 * the tagged byte displacement and the order of the two snapshot reads.
 * SF3 also requests NPCSurrender's action 86 on level 6. */
void NPCIQ(uint8_t *actor)
{
    extern int32_t NPCChooseCoverStance(uint8_t *);
    extern void NPCSetAwarenessLevel(uint8_t *, int32_t, int32_t);
    extern void NPCRecordPlayerSighting(uint8_t *);
    extern uint32_t ObjectNightVisionGetState(void);
    extern int32_t npcGetThreatFromPC(int16_t *);
    extern int32_t npcRequestKneelRelease(int16_t *);
    extern void NPCSetLOSFirstSeen(uint8_t *, int32_t);
    extern void doShootingLogic(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern uint8_t npcPCInvisibleFlag, npcGrenadeLandedCheck;
    extern int16_t bossSafeThreshold;
    extern uint8_t *gPlayerInfo;
    uint8_t *npc = actor;
    uint8_t *state, *weapon;
    int32_t alert;
    struct {
        uint32_t first, second;
    } snapshot;
    uint32_t mode;
    int32_t courage;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define U16(base, offset) (*(uint16_t *)((base) + (offset)))
#define U32(base, offset) (*(uint32_t *)((base) + (offset)))
/* Later decisions use the entry flags, not the live words changed by helpers. */
#define SNAP_MASK(field, mask, reg) ({ \
    register uint32_t maskValue __asm__(reg) = (mask); \
    uint32_t bits; \
    KEEP(maskValue); \
    bits = snapshot.field; \
    bits & maskValue; \
})
/* An unaligned flag pointer encodes its byte displacement in the low bits. */
#define TEST_FLAG(test, n) do { \
    uintptr_t word = (uintptr_t)PTR(npc, 16); \
    register int32_t remainder __asm__("$2") = word & 3; \
    int32_t bit; \
    uint32_t one; \
    bit = n; \
    if (remainder) { \
        remainder *= 8; \
        KEEP(remainder); \
        bit = remainder + n; \
        word &= ~3U; \
    } \
    remainder = bit >> 5; \
    bit &= 31; \
    one = 1; \
    remainder = (uint32_t)remainder << 2; \
    remainder = *(uint32_t *)(remainder + word); \
    one <<= bit; \
    test = remainder & one; \
} while (0)

    state = PTR(npc, 28);
    weapon = PTR(state, 8);
    KEEP(weapon);
    {
        uint32_t first = U32(state, 0);
        uint32_t second = U32(state, 4);
        snapshot.first = first;
        snapshot.second = second;
    }
    if (U32(weapon, 48) == 46 && !weapon[54]) {
        uint32_t flag;
        TEST_FLAG(flag, 10);
        if (!flag)
            U32(weapon, 48) = 0;
    }
    if (!(snapshot.first & 0x100))
        NPCChooseCoverStance(npc);
    {
        register uint32_t initial __asm__("$2") = snapshot.first;
        uint32_t invisible;
        alert = initial >> 6;
        invisible = npcPCInvisibleFlag;
        alert &= 1;
        if (invisible)
            U32(state, 4) &= ~0x00200000U;
    }
    {
        register uint32_t requestMask __asm__("$3") = 0x08000000;
        KEEP(requestMask);
        mode = U32(state, 4);
        requestMask |= 0x400;
        if ((mode & requestMask) == requestMask) {
            if (!U32(PTR(npc, 12), 388))
                CASRequestAction(S16(npc, 2), 114);
            else
                U32(state, 4) = mode & ~0x08000000U;
        }
    }
    if (U32(state, 4) & 0x00200000) {
        uint32_t awareness = U32(state, 12);
        uint32_t alertMode;
        alertMode = awareness & 0x30;
        if (!alertMode) {
            __asm__ volatile ("" : : : "$3");
            NPCSetAwarenessLevel(npc, 2, 0);
            if ((U32(state, 12) & 0x30) && state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
                U32(state, 0) |= 0x80000U;
        } else if (alertMode == 16) {
            NPCSetAwarenessLevel(npc, 2, 0);
        } else {
            NPCRecordPlayerSighting(npc);
        }
        if (!(snapshot.second & 0x1000) && (U32(state, 12) & 0x30)) {
            uint32_t kind = U32(weapon, 36);
            uint32_t temp;
            temp = kind & 0xf0;
            if (temp == 96 || temp == 64) {
                SysPostMessage(1, 2, 0xffff, 0xffff, U16(npc, 2) | 0xe0000, 0, 0, 0);
                U32(state, 4) |= 0x1000U;
            }
        }
        U32(state, 4) &= ~0x00200000U;
        if ((int8_t)weapon[57] < 0)
            U32(weapon, 36) &= ~0xf0U;
    }
    if (!(U32(state, 12) & 0x30) && alert) {
        NPCSetAwarenessLevel(npc, 2, 1);
        if (state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
            U32(state, 0) |= 0x80000U;
    }
    if ((U32(state, 12) & 0x30) == 16) {
        if (alert) {
            NPCSetAwarenessLevel(npc, 2, 1);
            if (state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
                U32(state, 0) |= 0x80000U;
        } else if (--U16(weapon, 42) == 0 && !(snapshot.first & 0x100) &&
                   !ObjectNightVisionGetState() && !SNAP_MASK(second, 0x1000000, "$3")) {
            NPCRecordPlayerSighting(npc);
        }
    }
    mode = U32(state, 12);
    if ((mode & 0x30) == 32) {
        uint32_t mask = 0x02000000;
        uint32_t flags;
        uint32_t forced;
        KEEP(mask);
        flags = snapshot.first;
        forced = flags & mask;
        if (forced) {
            register uint32_t kneelMask __asm__("$2") = 0x20000;
            uint32_t kneel;
            kneel = flags & kneelMask;
            if (kneel && npcGetThreatFromPC((int16_t *)npc) > bossSafeThreshold) {
                U32(state, 0) &= ~0x20000U;
                U32(weapon, 36) &= ~0x1f0000U;
                npcRequestKneelRelease((int16_t *)npc);
                weapon[56] = 0;
                U32(weapon, 36) |= 0x1f0000U;
            }
        } else if ((U32(PTR(npc, 20), 0) & 0x80000) &&
                   (mode & 15) != 3 && !SNAP_MASK(second, 0x10000, "$3")) {
            if (--U16(weapon, 42) == 0 && !(snapshot.first & 0x100))
                NPCSetAwarenessLevel(npc, 1, 4);
        } else if (alert && (PTR(npc, 8)[8] & 0x40)) {
            NPCSetLOSFirstSeen(npc, 1);
        }
        if (!(snapshot.first & 0x2000))
            doShootingLogic(npc, S16(PTR(npc, 20), 62));
        if (sf3_level_index[0] == 6 && (U32(state, 0) & 0x100000))
            CASRequestAction(S16(npc, 2), 86);
    }
    if (state[23] || SNAP_MASK(first, 0x800000, "$3"))
        return;
    U32(state, 0) &= ~0x10000U;
    if (snapshot.first & 0x04000000) {
        if (S16(state, 14) < 512) {
            U32(state, 0) |= 0x10000U;
            state[23] = 40;
        }
        U32(state, 0) &= ~0x04000000U;
    }
    if ((U32(state, 0) & 0x10340) != 64)
        return;
    {
        uint32_t finalMode = U32(state, 12);
        if (!(finalMode & 0x30) || npcGrenadeLandedCheck)
            return;
        if (!(U16(gameObjectsInfo + S16(npc, 2) * 76, 36) & 63))
            return;
        courage = state[19];
        if ((uint32_t)courage <= 50)
            return;
        {
            register uint32_t tactic __asm__("$3") = finalMode & 15;
            if (tactic == 1)
                return;
        }
        if (weapon[54])
            return;
    }
    if (S16(PTR(npc, 20), 62) < 80 && (snapshot.first & 0x800) &&
        S16(state, 14) >= (100 - courage) * 32)
        return;
    if (S16(PTR(gPlayerInfo, 24), 8) <= 0)
        return;
    if (!SNAP_MASK(first, 0x10000, "$3")) {
        uint32_t flag;
        TEST_FLAG(flag, 3);
        if (flag && !U32(weapon, 48)) {
            CASRequestAction(S16(npc, 2), 76);
            U32(weapon, 48) = 76;
        }
    }
    state[23] = 40;
    U32(state, 0) |= 0x10000U;
#undef TEST_FLAG
#undef SNAP_MASK
#undef U32
#undef U16
#undef S16
#undef PTR
#undef KEEP
}

/* SF3 unit: npc_face_direction | NPCFaceDirection */
#include "sf3/recovered.h"

int NPCFaceDirection(uint8_t *gobj, int32_t *target)
{
    extern int abs(int);
    extern int ratan2(int y, int x);
    extern int rcos(int a);
    extern int rsin(int a);
    extern int32_t sf_npc_face_direction_delta_801369d8[]; /* SF2 map: function-static "delta" #559 (SF2 0x801333B4, SF3 0x801369D8) */
    extern void MovementGobjSetOrientationXZ_l(uint8_t *gobj, int32_t *dir, int mode) __asm__("MovementGobjSetOrientationXZ");
    extern void MovementGobjRegisterCharacterMovement_l(uint8_t *gobj, int a, int b) __asm__("MovementGobjRegisterCharacterMovement");
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    uint8_t *move = *(uint8_t **)(npc + 8);
    int16_t *m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    int32_t fwd[4];
    int result = 1;
    int cur;
    int diff;
    int ad;

    fwd[0] = m[2];
    fwd[1] = m[5];
    fwd[2] = m[8];
    fwd[1] = -fwd[1];
    cur = ratan2(fwd[2], fwd[0]);
    diff = ratan2(target[2], target[0]) - cur;
    if (diff > 2048) {
        diff -= 4096;
    }
    if (diff < -2048) {
        diff += 4096;
    }
    ad = abs(diff);
    if (ad < 819) {
        *(uint32_t *)npc &= ~0x400;
        MovementGobjSetOrientationXZ_l(gobj, target, 0);
        MovementGobjRegisterCharacterMovement_l(gobj, 0, 6);
    } else {
    if (diff > 0) {
        cur += 819;
    } else {
        cur -= 819;
    }
    sf_npc_face_direction_delta_801369d8[0] = rcos(cur);
    sf_npc_face_direction_delta_801369d8[2] = rsin(cur);
    sf_npc_face_direction_delta_801369d8[1] = 0;
    MovementGobjSetOrientationXZ_l(gobj, sf_npc_face_direction_delta_801369d8, 0);
    MovementGobjRegisterCharacterMovement_l(gobj, 0, 6);
    result = 0;
    if (!(*(uint32_t *)npc & 0x400)) {
        *(int32_t *)(move + 16) = target[0];
        *(int32_t *)(move + 20) = target[1];
        *(int32_t *)(move + 24) = target[2];
        *(uint32_t *)npc |= 0x400;
    }
    }
    return result;
}

/* SF3 unit: npc_iq_every_frame | NPCIQEveryFrame */
#include "sf3/main_names.h"
#include <stdint.h>

/* NPCIQEveryFrame (SF3 retail MAIN 0x8008132C, 5,156 bytes; SF2 0x8007ED60; SYPHON.MAP name). Port of the SF2 claude-match-main-b draft
   (rounds 8-9) to SF3, finished by claude match-ovl rounds 20-21. Per-frame NPC brain: counts down the NPC/AI timers, handles the hit-flinch
   request (bits 3/10) and the threat-driven kneel, runs the point-action script (timer, step advance, kneel/shoot flags), walks the path
   (arrival test, end-point messages, next-point pick, crouch/roll/vault point modes), and finally faces/moves the gobj (aim arm, random actions,
   kill-zone DamageGOBJ) and records the 'saw player' bit.
   SF3 deltas against SF2: info->kind at +228, 'kind != 31', DamageGOBJ attacker 'kind == 23', the point-action advance test gains
   '&& !(npc->f0 & 0x1000)'. Needs the assembler flag --gp-store-load-hazard.
   FORCED (see the FORCED comments): the empty asm barrier with the timer as input, the script pointer local with a mixed field re-read,
   the w/m single-use temporaries in nqTestBit, the npc alias 'n', the obj->npc and obj->npc->ai re-reads, the single-use pathInfo y
   temporary, and the wait counter spelled through the word view of w24. */
typedef struct { int32_t x, y, z; } NqV3;
typedef struct { int32_t x, y, z, pad; } NqV4;
typedef struct { int16_t x, y, z; uint16_t flags; int16_t pad[2]; } NqPathPt;
typedef struct { int16_t action; uint16_t time; int16_t randMask; uint16_t moveMode; int16_t flags; } NqStep;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } NqMatrix;
typedef struct { uint8_t pad00[12]; NqMatrix *matrix; } NqModel;
typedef struct { uint8_t pad00[64]; int32_t pos[3]; int32_t pad4c; int32_t vel[3]; uint8_t pad5c[170]; int16_t h106; uint8_t pad108[76]; uint32_t w154; } NqMove;
typedef union { uint32_t flags; struct { int16_t id; uint16_t hi; } s; } NqTarget0;
typedef struct { NqTarget0 w0; uint8_t pad04[228]; uint32_t we8; } NqTarget;
typedef struct { uint8_t pad00[6]; int16_t h6; int16_t health; int16_t attacker; } NqHealth;
typedef struct { uint8_t pad00[228]; int32_t kind; } NqInfo;
typedef struct {
    int32_t pos[3]; int32_t pad0c; NqV4 dir; NqStep *script; union { uint32_t w; struct { uint32_t step : 4, pad4 : 4, wait : 5, pad13 : 3, kneel : 5, sawPlayer : 1, pad22 : 10; } b; } w24; int16_t timer; uint16_t pad2a;
    uint32_t pad2c; int32_t action; uint8_t b34, mode, b36, b37, b38; int8_t b39; uint8_t b3a, b3b, b3c;
} NqAi;
typedef struct { union { uint32_t w; struct { uint32_t pad0 : 13, shoot : 1, pad14 : 18; } b; } f0; uint32_t f1; } NqNpcFlags;
typedef struct {
    NqNpcFlags fl; NqAi *ai; union { uint32_t w; struct { uint32_t ptMode : 4, aware : 2, pad6 : 26; } b; } w0c; uint16_t pad10; uint8_t point, b13, b14, b15, b16, b17;
} NqNpc;
typedef struct NqObj {
    int16_t pad00, id; uint32_t pad04; NqModel *model; NqMove *move; uint8_t *bits; NqTarget *target;
    NqHealth *health; NqNpc *npc; NqInfo *info;
} NqObj;
typedef struct { uint8_t pad00[36]; uint16_t h24; uint8_t pad26[4]; uint8_t b2a; uint8_t pad2b[33]; } NqGameObjInfo;

extern NqObj *gPlayerInfo, *gPlayer2Info;
extern NqObj **gGobjArray;
extern NqGameObjInfo *gameObjectsInfo;
extern uint8_t *gLevData2;
extern uint8_t gMultiPlayerFlag;
extern int32_t gExeTick;
extern int16_t D_80122596, pointActionMoveMode, aimID, D_8012258C, D_80122400;
extern int32_t D_80122554;
extern NqPathPt *pathInfo;
extern NqV4 D_801369E8;
extern NqV3 npcPos;
extern void (*sf3_npc_hook_second)(NqObj *);
extern int32_t npcGetThreatFromPC(NqObj *);
extern void npcRequestKneel(NqObj *);
extern void npcRequestKneelRelease(NqObj *);
extern void CASRequestAction(int32_t, int32_t);
extern void NPCSound(int32_t, NqMove *, int32_t, int32_t);
extern void doPointAction(NqObj *, int32_t);
extern int rand(void);
extern void NPCThrowGrenade(NqObj *, NqV3 *);
extern void NPCApplyPathModeAction(NqPathPt *, NqObj *, int32_t);
extern void NPCRethinkNextPoint(NqObj *, NqPathPt *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern int32_t NPCPickNextPoint(NqObj *, NqPathPt *, int32_t);
extern void npcMovementGobjSetPathEndPoints(NqObj *, int32_t, int32_t, int32_t);
extern void GTEMath_VectorNormal(NqV4 *, NqV4 *);
extern void MovementGobjSetOrientationXZ(NqObj *, NqV4 *, int32_t);
extern void NPCFaceDirection(NqObj *, NqV4 *);
extern void MovementGobjRegisterCharacterMovement(NqObj *, NqV4 *, int32_t);
extern void DamageGOBJ(int32_t, int32_t, int32_t, int32_t, int32_t);
extern void NPCRandomActions(NqObj *);
static inline int32_t nqTestBit(uint8_t *p, int32_t n)
{
    uint32_t *b = (uint32_t *)p;

    if ((uint32_t)b & 3) {
        n += ((uint32_t)b & 3) * 8;
        b = (uint32_t *)((uint32_t)b & ~3);
    }
    {
        /* FORCED: single-use w/m temporaries - the mask is built before the word load (li a3,1 right after the andi); plain 'b[n >> 5] & (1 << (n & 31))' or w only differs */
        int32_t w = n >> 5;
        uint32_t m = 1 << (n & 31);

        return b[w] & m;
    }
}

void NPCIQEveryFrame(NqObj *obj)
{
    NqNpcFlags f;
    NqV3 cad;
    NqV3 target;
    NqV3 pos;
    NqV3 off;
    NqNpc *npc;
    NqAi *ai;
    NqStep *step;
    int32_t aim, y, tid, cur, mode, action, index, point, kind, id, a, b;
    NqObj *tobj;
    NqTarget *tgt;

    npc = obj->npc;
    ai = npc->ai;
    mode = ai->mode;
    if (npc->b16 != 0 && npc->b16 < 255)
        npc->b16--;
    if (npc->b17 != 0 && npc->b17 < 255)
        npc->b17--;
    if (ai->b38 != 0)
        ai->b38--;
    if (ai->b39 > 0) {
        ai->b39--;
        if (ai->b39 == 0) {
            ai->b39--;
            npc->fl.f1 |= 0x200000;
        }
    }
    if (ai->action == 62) {
        if (ai->b34 != 0) {
            if (npc->b16 == 0 && !(obj->target->w0.flags & 0x200000) && npcGetThreatFromPC(obj) >= 2744) {
                ai->w24.b.kneel = 0;
                npcRequestKneel(obj);
            }
            ai->b34--;
        } else
            ai->action = 0;
    }
    if (ai->b36 != 0) {
        ai->b36--;
        if (ai->b36 == 15) {
            uint8_t *flagp = obj->bits;

            if (nqTestBit(flagp, 3) && D_80122596 != obj->id && !nqTestBit(flagp, 10)) {
                CASRequestAction(obj->id, 46);
                ai->action = 46;
                D_80122596 = obj->id;
            }
        }
    } else if (obj->target->we8 & 0x8000) {
        if (obj == gPlayerInfo || obj == gPlayer2Info)
            kind = obj->info->kind;
        else
            kind = gameObjectsInfo[obj->id].h24 & 0x3F;
        if (kind != 31) {
            id = obj->target->w0.s.id;
            if (id == gPlayerInfo->id || (gMultiPlayerFlag && id == gPlayer2Info->id)) {
                if (npc->fl.f0.w & 0x40) {
                    if (obj->health->h6 > 200) {
                        if (npc->b13 < 80)
                            npc->b13 += 20;
                        else
                            npc->b13 -= 20;
                        if (obj->bits[12] == 2)
                            npcRequestKneelRelease(obj);
                        else
                            npcRequestKneel(obj);
                    }
                    ai->b36 = 20;
                }
            }
        }
    }
    if (npc->w0c.w & 0x30) {
        if (((gExeTick + obj->id) & 0x1F) == 0)
            NPCSound(0, obj->move, 960, obj->id);
    }
    if (npc->fl.f0.w & 0x100) {
        index = ai->w24.b.step;
        step = ai->script; /* FORCED: pointer local for the script; the doPointAction arm below re-reads ai->script (no call between) as retail does */
        {
            uint16_t t;

            t = ai->timer;
            __asm__ volatile ("" : : "r"(t)); /* FORCED: empty asm barrier - keeps the timer lhu after lw script and gives t a0 (extra ref) */
            action = step[index].action;
            pointActionMoveMode = step[index].moveMode;
            if (t == 0x7FFE || t == 0x7FFF)
                doPointAction(obj, ai->script[index].action);
            else
                ai->timer = t - 1;
        }
        mode = pointActionMoveMode;
        if (ai->timer <= 0 || (npc->fl.f1 & 0x2000) || (action == 11 && (npc->w0c.w & 0x30) == 0x20 && !(npc->fl.f0.w & 0x1000))) {
            index++;
            if (action == 0) {
                npc->fl.f0.w &= ~0x100;
                ai->timer = 0;
                ai->w24.b.step = 0;
                npc->fl.f0.w = (npc->fl.f0.w | 0x200) & ~0x2000;
                npc->fl.f1 &= ~0x2000;
                mode = ai->mode;
                ai->w24.b.wait = 0;
            } else {
                ai->timer = ai->script[index].time;
                if (ai->script[index].randMask)
                    ai->timer += ai->script[index].randMask & rand();
                npc->fl.f0.b.shoot = ai->script[index].flags;
                if (npc->fl.f0.w & 0x2000)
                    ai->w24.b.kneel = 0;
                doPointAction(obj, ai->script[index].action);
                ai->w24.b.step = index;
            }
        }
        D_801369E8 = ai->dir;
    } else if (npc->fl.f1 & 0x800) {
        cad.x = pathInfo[npc->b14].x;
        cad.y = pathInfo[npc->b14].y;
        cad.z = pathInfo[npc->b14].z;
        NPCThrowGrenade(obj, &cad);
        D_801369E8 = ai->dir;
    }
    f = npc->fl;
    if (!(f.f0.w & 0x100)) {
        if (pathInfo == 0) {
            mode = 6;
            goto face;
        }
        if ((f.f0.w & 0x400) || (!(f.f0.w & 0x800000) && (f.f0.w & 0x30000)))
            mode = 6;
        else if (!(f.f0.w & 0x200)) {
            target.x = pathInfo[npc->point].x;
            target.y = pathInfo[npc->point].y;
            target.z = pathInfo[npc->point].z;
            off.x = obj->move->vel[0] / 4096;
            off.y = obj->move->vel[1] / 4096;
            off.z = obj->move->vel[2] / 4096;
            pos.x = obj->move->pos[0] + off.x;
            pos.y = obj->move->pos[1] + off.y;
            pos.z = obj->move->pos[2] + off.z;
            D_801369E8.x = target.x - pos.x;
            D_801369E8.y = target.y - pos.y;
            D_801369E8.z = target.z - pos.z;
            if (ai->dir.x * D_801369E8.x + ai->dir.z * D_801369E8.z <= 0) {
                cur = npc->point;
                if (cur == npc->b15) {
                    if (npc->fl.f0.w & 0x18000000) {
                        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x90000 | (((cur << 9) | obj->id) & 0xFFFF), 0, 0, 0);
                        mode = 6;
                        obj->npc->fl.f0.w = (obj->npc->fl.f0.w | 0x20000) & ~0x800000;
                        npc->fl.f0.w &= ~0x10000000;
                        npc->fl.f0.w &= ~0x08000000;
                    }
                    npc->b15 = 255;
                } else if (npc->fl.f1 & 0x4000000)
                    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x90000 | (((cur << 9) | obj->id) & 0xFFFF), 0, 0, 0);
                npc->fl.f0.w &= ~0x80000;
                if (!((npc->fl.f0.w & 0x1000) || (npc->w0c.w & 0x30) == 0x10) || (npc->fl.f0.w & 0x800000))
                    NPCApplyPathModeAction(pathInfo, obj, 0);
                else
                    NPCApplyPathModeAction(pathInfo, obj, 6);
            }
            if (f.f0.w & 0x80000) {
                if (!(f.f0.w & 0x800000))
                    NPCRethinkNextPoint(obj, pathInfo);
                npc->fl.f0.w &= ~0x80000;
            }
        }
        f = npc->fl;
        if ((f.f0.w & 0x200) && (obj->move->w154 & 0x40000)) {
            if (((ai->w24.w >> 8) & 0x1F) == 0) {
                if (mode != 6) {
                    NqNpc *n = obj->npc; /* FORCED: duplicate alias of npc */

                    point = npc->point;
                    if (!(n->fl.f1 & 0x40))
                        n->w0c.b.ptMode = (pathInfo[point].flags & 0xF0) >> 4;
                    if (obj->npc->fl.f1 & 0x40000) { /* FORCED: re-read of obj->npc (npc holds it, no call between) */
                        if (sf3_npc_hook_second)
                            sf3_npc_hook_second(obj);
                    }
                    if (NPCPickNextPoint(obj, pathInfo, point)) {
                        target.x = pathInfo[npc->point].x;
                        target.y = pathInfo[npc->point].y;
                        target.z = pathInfo[npc->point].z;
                        npcMovementGobjSetPathEndPoints(obj, point, npc->point, 0);
                        ai->dir.x = target.x - npcPos.x;
                        ai->dir.y = target.y - npcPos.y;
                        ai->dir.z = target.z - npcPos.z;
                        y = pathInfo[point].y; /* FORCED: single-use int temp (lh, not lhu) */
                        obj->move->h106 = y;
                        GTEMath_VectorNormal(&ai->dir, &ai->dir);
                        D_801369E8 = ai->dir;
                        npc->fl.f0.w &= ~0x200;
                        if (npc->w0c.w & 0x30) {
                            a = (pathInfo[npc->point].flags & 0xF00) >> 8;
                            b = (pathInfo[ai->b3c].flags & 0xF00) >> 8;
                            if (a == b) {
                                ai->w24.b.kneel = 0;
                                if (a == 4)
                                    npcRequestKneel(obj);
                                else if (a == 5) {
                                    mode = 8;
                                    MovementGobjSetOrientationXZ(obj, &ai->dir, 0);
                                    CASRequestAction(obj->id, 46);
                                    ai->action = 46;
                                } else if (a == 6) {
                                    mode = 8;
                                    MovementGobjSetOrientationXZ(obj, &ai->dir, 0);
                                    CASRequestAction(obj->id, 111);
                                    ai->action = 111;
                                }
                            } else if (a == 6) {
                                if (obj->bits[12] == 2 && !(f.f0.w & 0x4000)) {
                                    CASRequestAction(obj->id, 12);
                                    npc->fl.f0.w |= 0x4000;
                                }
                                npc->b16 = 255;
                                mode = 8;
                            }
                        }
                    } else
                        mode = 6;
                }
                if (mode == 6)
                    NPCApplyPathModeAction(pathInfo, obj, 0);
            } else {
                mode = 6;
                /* FORCED: wait counter via the word view of w24 (the wait bitfield test/increment is 4 bytes longer) */
                ai->w24.w = (ai->w24.w & ~0x1F00) | ((((ai->w24.w >> 8) & 0x1F) + 1) & 0x1F) << 8;
            }
        }
    }
face:
    f = npc->fl;
    if (f.f0.w & 0x400)
        NPCFaceDirection(obj, &ai->dir);
    else if (npc->w0c.w & 0x1000)
        MovementGobjRegisterCharacterMovement(obj, 0, 6);
    else if (mode == 6 || npc->point == ai->b3c || (f.f0.w & 0x200)) {
        if ((npc->fl.f0.w & 2) && obj->health->health > 0 && ai->b37 > 20) {
            id = obj->health->attacker;
            if (!((id == gPlayerInfo->id || (gMultiPlayerFlag && id == gPlayer2Info->id))
                  && gGobjArray[id]->info->kind == 23))
                id = -1;
            DamageGOBJ(id, id, obj->id, 0x7FFF, 77);
        } else {
          if (npc->fl.f1 & 0x800) {
            D_801369E8.y = 0;
            MovementGobjRegisterCharacterMovement(obj, &D_801369E8, 6);
          } else if ((npc->w0c.w & 0x30) == 0x20
                   && !(!(obj->target->w0.flags & 0x20000) && (npc->fl.f0.w & 0x800) && ai->b3b > 20 && obj->id == aimID)) {
            tgt = obj->target;
            aim = 0;
            tobj = 0;
            tid = tgt->w0.s.id;
            if (tid >= 0)
                tobj = gGobjArray[tid];
            if (tobj == 0 || !(tgt->w0.flags & 0xA0000)) {
                if (gameObjectsInfo[obj->id].b2a == 2
                    && (tid == gPlayerInfo->id || (gMultiPlayerFlag && tid == gPlayer2Info->id)))
                    aim = 1;
                else {
                    D_801369E8.x = 0;
                    D_801369E8.z = 0;
                }
            } else if (tid != gPlayerInfo->id && !(gMultiPlayerFlag && tid == gPlayer2Info->id)) {

                NqMatrix *m = tobj->model->matrix;

                target.x = m->t[0];
                target.y = m->t[1];
                target.z = m->t[2];
                target.y = -target.y;
                D_801369E8.x = target.x - npcPos.x;
                D_801369E8.y = target.y - npcPos.y;
                D_801369E8.z = target.z - npcPos.z;
                D_801369E8.y = 0;
                GTEMath_VectorNormal(&D_801369E8, &D_801369E8);
            } else if (gLevData2[44] || (npc->fl.f1 & 0x1000))
                aim = 1;
            if (aim) {
                /* FORCED: obj->npc->ai re-read (npc/ai hold it) */
                D_801369E8.x = obj->npc->ai->pos[0] - npcPos.x;
                D_801369E8.y = obj->npc->ai->pos[1] - npcPos.y;
                D_801369E8.z = obj->npc->ai->pos[2] - npcPos.z;
            }
            D_801369E8.y = 0;
            MovementGobjRegisterCharacterMovement(obj, &D_801369E8, 6);
          } else
            MovementGobjRegisterCharacterMovement(obj, 0, 6);
        }
        if ((npc->w0c.w & 0x30) == 0x20 && !(f.f0.w & 0x100) && ai->action == 0)
            NPCRandomActions(obj);
    } else {
        NqMatrix *m;

        ai->b3b = 0;
        m = obj->model->matrix;
        target.x = m->m[0][2];
        target.y = m->m[1][2];
        target.z = m->m[2][2];
        target.y = -target.y;
        if (mode == 8 && ai->w24.b.sawPlayer && obj->bits[12] != 2 && (f.f0.w & 0x200) && ai->action == 0) {
            CASRequestAction(obj->id, 72);
            ai->action = 72;
        }
        MovementGobjRegisterCharacterMovement(obj, &D_801369E8, mode);
    }
    CASRequestAction(obj->id, 5);
    ai->w24.b.sawPlayer = nqTestBit(obj->bits, 1) != 0;
    if (D_8012258C && D_80122554)
        SysPostMessage(24, 4, obj->id, D_80122400, 0, 0, 0, 0);
}
/* SF3 unit: npc_get_generator_index | NPCGetGeneratorIndex */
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
/* SF3 unit: npc_generator_remaining | NPCGetGeneratorNumRemaining */
#include "sf3/recovered.h"

extern uint8_t *sf3_npc_generator_table;

uint32_t NPCGetGeneratorNumRemaining(uint32_t index)
{
    index = (index << 4) + (uint32_t)sf3_npc_generator_table;
    return *(uint32_t *)index & 0x7ff;
}

/* SF3 unit: npc_generator_num_alive | NPCGetGeneratorNumAlive */
#include "sf3/recovered.h"

/* Authored views: a game object's record at +0x18 holds its hit points at
 * +8. Original layouts are unavailable. */
typedef struct SfNpcHealthView {
    uint8_t unknown_00[8];
    int16_t hitpoints;
} SfNpcHealthView;

typedef struct SfNpcGobjView {
    uint8_t unknown_00[0x18];
    SfNpcHealthView *health;
} SfNpcGobjView;

extern int32_t npcGetActive(int32_t restart, int32_t type);
extern int32_t NPCGetGeneratorIndex(int32_t npc);

int32_t NPCGetGeneratorNumAlive(int32_t generator)
{
    int32_t alive = 0;
    int32_t npc;
    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
        if (NPCGetGeneratorIndex(npc) == generator) {
            if (((SfNpcGobjView *)(uintptr_t)gGobjArray[npc])->health->hitpoints > 0)
                alive++;
        }
    }
    return alive;
}
