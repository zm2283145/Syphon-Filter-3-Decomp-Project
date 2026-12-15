/* SF3 unit: npc_kill | NPCKill */
#include "sf3/recovered.h"

/* Adapted from Claude's SF2 NPCKill port (MIT, see LICENSE).
 * FORCED: register lifetimes, staged address and signed field calculations,
 * intermediate volatile Y stores and empty barriers are listed in the manifest.
 * The fourth word of the movement copy is vector padding, not a coordinate. */
typedef struct {
    int16_t x, y, z;
    uint16_t flags;
    int8_t links[3], pad;
} PathPoint;

typedef struct {
    uint32_t flags, unused, damage;
    uint8_t pad[24];
} WeaponInfo;

typedef struct {
    int32_t x, y, z;
    unsigned :32;
} Vec;

int32_t NPCKill(int32_t actorId, int32_t otherId, Vec *trajectory)
{
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, PathPoint **);
    extern void NPCSoundGobj(int32_t, int32_t, int32_t, int32_t);
    extern void NPCSetLOSFirstSeen(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern int32_t npcFindPathPointLink(PathPoint *, int32_t, uint32_t, uint32_t);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *, int32_t, int32_t, int32_t);
    extern void PhysicsCalculateInitialVelocityForTrajectory(Vec *, Vec *, int32_t, int32_t, Vec *);
    extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);
    extern void NPCShortScream(int32_t, int32_t);
    extern PathPoint *pathInfo;
    extern WeaponInfo gWeaponInfo[] __asm__("gWeaponInfoFlags");
    extern int16_t gTaserGobjID, aimID;
    register int32_t actor __asm__("$23") = actorId;
    int32_t other = otherId;
    register uint8_t *npc __asm__("$18");
    uint8_t *ai;
    int32_t result;
    struct {
        int32_t pathMode, pad;
        Vec first, self, difference, test;
        int32_t distance[2];
        Vec selected;
    } frame;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define S16(base, off) (*(int16_t *)((base) + (off)))
#define U16(base, off) (*(uint16_t *)((base) + (off)))
#define U32(base, off) (*(uint32_t *)((base) + (off)))
#define NPC(index) ((uint8_t *)gGobjArray[(index)])
#define MOTION(npc) PTR(npc, 12)
#define WEAPON(npc) PTR(PTR(npc, 28), 8)
#define OBJECT(npc) (gameObjectsInfo + 76 * S16(npc, 2))
#define READ_POINT(dest, link, earlyActor) do { \
    register uint32_t offset __asm__("$2") = (uint32_t)(link) * 3; \
    PathPoint *base = pathInfo; \
    PathPoint *point; \
    int32_t coordinate; \
    int32_t z; \
    __asm__("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base)); \
    offset <<= 2; \
    point = (PathPoint *)(offset + (uintptr_t)base); \
    coordinate = point->x; \
    KEEP(coordinate); \
    (dest).x = coordinate; \
    coordinate = point->y; \
    KEEP(coordinate); \
    if (earlyActor) { \
        callActor = npc; \
        KEEP(callActor); \
    } \
    (dest).y = coordinate; \
    z = point->z; \
    KEEP(z); \
    if (earlyActor) { \
        callLink = (link); \
        KEEP(callLink); \
    } else { \
        callActor = npc; \
        KEEP(callActor); \
    } \
    (dest).z = z; \
} while (0)
#define PREP_TARGET() do { \
    int32_t ownIndex = S16(npc, 2); \
    uintptr_t offset; \
    base = gameObjectsInfo; \
    __asm__("" : "=r"(ownIndex), "=r"(base) : "0"(ownIndex), "1"(base)); \
    offset = 76 * ownIndex; \
    object = (uint8_t *)(offset + (uintptr_t)base); \
    target = U32(object, 48); \
} while (0)
#define VALID_TARGET() ({ \
    int32_t index = S16(targetNpc, 2); \
    uintptr_t offset; \
    register uint8_t *info __asm__("$2"); \
    int32_t kind; \
    register int32_t expected __asm__("$2"); \
    offset = 76 * index; \
    info = (uint8_t *)(offset + (uintptr_t)base); \
    kind = info[42]; \
    expected = 43; \
    __asm__("" : "=r"(kind), "=r"(expected) : "0"(kind), "1"(expected)); \
    kind == expected; \
})
#define DAMAGE_TARGET(updateResult) do { \
    uint32_t weaponIndex = U16(object, 36) & 63; \
    register uint32_t word __asm__("$2"); \
    int32_t field; \
    register int32_t packed __asm__("$2"); \
    register int32_t sentinel __asm__("$2"); \
    int32_t id, hit; \
    word = gWeaponInfo[weaponIndex].damage; \
    word >>= 6; \
    field = word & 1023; \
    sentinel = 1022; \
    if (field != sentinel) \
        packed = field; \
    else \
        packed = -2; \
    field = (uint32_t)packed << 16; \
    field >>= 16; \
    __asm__("" : : "r"(field)); \
    if (updateResult) \
        result = 18; \
    id = S16(npc, 2); \
    hit = S16(targetNpc, 2); \
    DamageGOBJ(id, id, hit, field, 2194); \
} while (0)
#define COPY_POSITION(offset) do { \
    *(Vec *)(movement + (offset)) = frame.self; \
} while (0)

    npc = NPC(actor);
    ai = PTR(npc, 28);
    LevelGetPathInfo(S16(npc, 2), &frame.pathMode, &pathInfo);
    NPCSoundGobj(3, actor, 0, 640);
    NPCSetLOSFirstSeen(npc, 0);
    npc[39] &= ~1;
    CASRequestAction(S16(npc, 2), 45);
    result = 0;
    if (U32(WEAPON(npc), 36) & 0x001f0000U) {
        if ((gWeaponInfo[U16(OBJECT(npc), 36) & 63].flags & 7) &&
            S16(PTR(npc, 24), 14) != 89 && S16(PTR(npc, 24), 14) != 18) {
            int32_t invalid = -1;
            uint8_t *aim;
            aim = PTR(npc, 20);
            S16(aim, 0) = invalid;
            {
                register uint8_t *state __asm__("$2") = PTR(npc, 28);
                uint8_t *weapon;
                register uint32_t mask __asm__("$2");
                uint32_t flags;
                weapon = PTR(state, 8);
                mask = 0xffe70000U;
                KEEP(mask);
                flags = U32(weapon, 36);
                mask |= 0xffff;
                U32(weapon, 36) = mask & flags;
            }
            U32(ai, 0) |= 0x01000000U;
        } else {
            U32(WEAPON(npc), 36) &= ~0x001f0000U;
        }
    }
    if (!(U32(MOTION(npc), 340) & 0x00040000U))
        goto cleanup;

    {
        uint32_t pathType = (pathInfo[ai[18]].flags & 0xf00) >> 8;
        if (pathType != 7)
            goto find_away;
    }
    {
        int32_t callLink = npcFindPathPointLink(pathInfo, ai[18], 128, 128);
        uint8_t *callActor;
        int32_t target;
        register uint8_t *targetNpc __asm__("$5");
        uint8_t *object;
        uint8_t *base;
        KEEP(callLink);
        if (callLink < 0)
            goto cleanup;
        READ_POINT(frame.first, callLink, 0);
        npcMovementGobjSetPathEndPoints(callActor, ai[18], callLink, 0);
        frame.first.y += 64;
        PhysicsCalculateInitialVelocityForTrajectory((Vec *)MOTION(npc), &frame.first, 1351, 170, trajectory);
        frame.first.y -= 64;
        S16(MOTION(npc), 262) = frame.first.y;
        PREP_TARGET();
        result = 16;
        if (target >= 0) {
            targetNpc = NPC(target);
            if (targetNpc && VALID_TARGET()) {
                DAMAGE_TARGET(1);
            }
        }
        if (result == 16 && S16(npc, 2) != gTaserGobjID &&
            pathInfo[ai[18]].y - frame.first.y > 320)
            NPCShortScream(S16(npc, 2), 2);
        U32(WEAPON(npc), 36) |= 0x400000;
        goto moving;
    }
find_away:
    {
        int32_t selected;
        int32_t bestDistance;
        int32_t index;
        uint8_t *model;
        register uintptr_t otherOffset __asm__("$3");
        uint8_t **npcs;
        register uint8_t **slot __asm__("$3");
        register int32_t otherX __asm__("$7"), otherY, otherZ __asm__("$8");
        register uint32_t *difference __asm__("$4"), *normal __asm__("$5");
        if (other < 0)
            goto cleanup;
        otherOffset = (uint32_t)other << 2;
        npcs = (uint8_t **)gGobjArray;
        slot = (uint8_t **)(otherOffset + (uintptr_t)npcs);
        KEEP(slot);
        model = PTR(*slot, 8);
        if (!model)
            goto cleanup;
        selected = -1;
        KEEP(selected);
        {
            uint8_t *joint = PTR(model, 12);
            otherX = U32(joint, 20);
            KEEP(otherX);
            frame.first.x = otherX;
            otherY = U32(joint, 24);
            *(volatile int32_t *)&frame.first.y = otherY;
            otherZ = U32(joint, 28);
            otherY = -otherY;
            frame.first.y = otherY;
            frame.first.z = otherZ;
        }
        {
            uint8_t *npcModel = PTR(npc, 8);
            uint8_t *joint;
            int32_t ownX, ownY, ownZ;
            bestDistance = 0;
            joint = PTR(npcModel, 12);
            difference = (uint32_t *)&frame.difference;
            ownX = U32(joint, 20);
            normal = difference;
            frame.self.x = ownX;
            ownY = U32(joint, 24);
            otherX -= ownX;
            *(volatile int32_t *)&frame.self.y = ownY;
            ownY = -ownY;
            ownZ = U32(joint, 28);
            KEEP(ownZ);
            otherY -= ownY;
            frame.self.y = ownY;
            frame.difference.x = otherX;
            *(volatile int32_t *)&frame.difference.y = otherY;
            frame.difference.y = 0;
            __asm__ volatile ("" : : : "memory");
            otherZ -= ownZ;
            frame.self.z = ownZ;
            frame.difference.z = otherZ;
        }
        GTEMath_VectorNormal(difference, normal);
        index = 0;
        frame.first.x += frame.difference.x;
        frame.first.y += frame.difference.y;
        frame.first.z += frame.difference.z;
        do {
            register int32_t nodeIndex __asm__("$3") = ai[18];
            PathPoint *points;
            PathPoint *node;
            uintptr_t offset;
            PathPoint *point;
            uint8_t *linkAddress;
            uint32_t type;
            KEEP(nodeIndex);
            offset = 3 * nodeIndex;
            points = pathInfo;
            offset <<= 2;
            node = (PathPoint *)(offset + (uintptr_t)points);
            linkAddress = (uint8_t *)(index + (uintptr_t)node);
            other = (int8_t)linkAddress[8];
            KEEP(other);
            if (other == index || other < 0)
                continue;
            offset = 12 * other;
            point = (PathPoint *)(offset + (uintptr_t)points);
            KEEP(point);
            type = (point->flags & 0xf00) >> 8;
            if (type != 1 || (point->flags & 15) != 1)
                continue;
            {
                register int32_t *from __asm__("$4") = &frame.first.x;
                register int32_t *to __asm__("$5");
                int32_t *distance;
                register int32_t coordinate, z __asm__("$3");
                coordinate = point->x;
                frame.test.x = coordinate;
                coordinate = point->y;
                to = &frame.test.x;
                *(volatile int32_t *)&frame.test.y = coordinate;
                __asm__ volatile ("" : : : "memory");
                z = point->z;
                coordinate = frame.first.y;
                distance = frame.distance;
                frame.test.y = coordinate;
                frame.test.z = z;
                EGSGeometry_GetFuzzyDistancePoint2Point(from, to, distance);
            }
            if (bestDistance < frame.distance[0]) {
                selected = other;
                bestDistance = frame.distance[0];
            }
        } while (++index < 3);

        if (selected >= 0) {
            register uint8_t *targetNpc __asm__("$5");
            uint8_t *object;
            uint8_t *base;
            int32_t target;
            uint8_t *callActor;
            int32_t callLink;
            READ_POINT(frame.selected, selected, 1);
            npcMovementGobjSetPathEndPoints(callActor, ai[18], callLink, 0);
            frame.selected.y += 64;
            PhysicsCalculateInitialVelocityForTrajectory((Vec *)MOTION(npc), &frame.selected, 1351, 170, trajectory);
            frame.selected.y -= 64;
            PREP_TARGET();
            result = 18;
            if (target < 0)
                goto moving;
            targetNpc = NPC(target);
            if (!targetNpc || !VALID_TARGET())
                goto moving;
            DAMAGE_TARGET(0);
        } else {
            register uint8_t *movement __asm__("$4");
            if (MOTION(npc)[258] == 3 && sf3_level_index[0] != 18)
                goto cleanup;
            frame.self.y = pathInfo[ai[18]].y;
            movement = PTR(MOTION(npc), 344);
            U32(movement, 64) = (U32(movement, 64) | 64) & ~128U;
            COPY_POSITION(68);
            COPY_POSITION(84);
        }
    }
moving:
    MOTION(npc)[258] = 3;
cleanup:
    if (U32(ai, 0) & 0x8000) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)npc);
        U32(ai, 0) &= ~0x8000U;
    }
    if (actor == aimID)
        aimID = -1;
    return result;
#undef COPY_POSITION
#undef DAMAGE_TARGET
#undef VALID_TARGET
#undef PREP_TARGET
#undef READ_POINT
#undef OBJECT
#undef WEAPON
#undef MOTION
#undef NPC
#undef U32
#undef U16
#undef S16
#undef PTR
#undef KEEP
}

/* SF3 unit: npc_do_damage | NPCDoDamage */
#include "sf3/recovered.h"

/* NPCDoDamage: name from the SF2 shape twin; ported from SF2 src/recovered/sf2_npc_do_damage.c (same callee sequence
 * NPCSoundGobj, NPCDamaged, NPCRecordPlayerSighting, NPCSetAwarenessLevel, CASRequestAction, SysPlaySong, SysPostMessage).
 * SF3's player info record moves the movement-state word from +0x20C to +0x224. */

void NPCDoDamage(uint8_t *npc)
{
    extern int16_t msggameDamageSenderID;
    extern int32_t gLevelGameObjCount;
    extern int32_t npcPos[4];
    extern uint8_t gPlayerInfo[];
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void NPCDamaged(int32_t npc, int32_t sender);
    extern void NPCRecordPlayerSighting(uint8_t *npc);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t reason);
    extern void CASRequestAction(int16_t index, int32_t action);
    extern int32_t rand(void);
    extern void SysPlaySong(int32_t bank, int32_t sound, uint8_t *gobj, int32_t *position);
    uint8_t *ai;
    uint8_t *pos;
    int16_t hits;
    int32_t maxHits;

    maxHits = *(int16_t *)(*(uint8_t **)(npc + 0x18) + 6);
    ai = *(uint8_t **)(npc + 0x1c);
    if (maxHits < 100) {
        maxHits = 100;
    }
    NPCSoundGobj(3, msggameDamageSenderID, 0,
                 *(int16_t *)(*(uint8_t **)(npc + 0x18) + 8) * 64000 / maxHits + 0x280);
    hits = *(int16_t *)(*(uint8_t **)(npc + 0x18) + 8);
    if (hits > 0 && hits != -2) {
        if (msggameDamageSenderID >= 0 && msggameDamageSenderID < gLevelGameObjCount) {
            NPCDamaged(*(int16_t *)(npc + 2), msggameDamageSenderID);
        }
        pos = *(uint8_t **)(*(uint8_t **)(npc + 8) + 0xc);
        npcPos[0] = *(int32_t *)(pos + 0x14);
        npcPos[1] = *(int32_t *)(pos + 0x18);
        npcPos[2] = *(int32_t *)(pos + 0x1c);
        npcPos[1] = -npcPos[1];
        NPCRecordPlayerSighting(npc);
        NPCSetAwarenessLevel(npc, 2, 3);
        if (*(int16_t *)(*(uint8_t **)(npc + 0x18) + 0xc) != 0 && !(*(uint32_t *)ai & 1)
            && !(*(uint32_t *)(ai + 4) & 0x400)) {
            if (ai[0x13] > 0x28) {
                ai[0x13] -= 0x14;
            }
            *(uint32_t *)ai |= 0x10000;
            ai[0x17] = 0x28;
            if (ai[0x16] == 0 && (*(uint32_t *)(gPlayerInfo + 0x224) & 0x14d2)) {
                if (!(*(uint32_t *)ai & 0x4000)) {
                    CASRequestAction(*(int16_t *)(npc + 2), 0xb);
                    *(uint32_t *)ai |= 0x4000;
                }
                ai[0x16] = 0xff;
                ai[0x17] = 0xff;
            }
        }
        SysPlaySong(2, rand() % 5 + 0x25, npc, 0);
    } else if (!(**(uint32_t **)(npc + 0x1c) & 4)) {
        SysPostMessage(1, 2, 0xffff, 0xffff, *(uint16_t *)(npc + 2) | 0x70000, 0, 0, 0);
    }
}
/* SF3 unit: npc_do_action | NPCDoAction */
#include "sf3/main_names.h"
/* SF3 MAIN 0x80084770: ported from SF2 src/recovered/sf2_sweep_round7.c (NPCDoAction) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_801150A0->D_80117D74, func_8007ED60->func_8008132C. */
#include "sf2/recovered.h"
#include "sf3/scratchpad.h"

/* NPCDoAction: per-frame NPC action update. Retail places it directly after the matched NPCDoDamage (0x80081EBC, 696 bytes), as in the January SYPHON.MAP. The two scratchpad calls use SF_SCRATCHPAD_CALL1. */
void NPCDoAction(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, w; } V4;
    typedef struct { uint8_t r, g, b; } C3;
    extern V4 npcPos;
    extern int16_t gTaserGobjID[];
    extern int32_t pathInfo;
    extern uint8_t tbl[] __asm__("D_80117D74");
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, int32_t *);
    extern void NPCScreamPlay(int32_t);
    extern void func_8008132C(uint8_t *);
    extern void NPCAim(uint8_t *);
    extern void ShadowSetColor(uint8_t *, C3 *, int32_t);
    extern void NPCPutFireOnNPCMove(int32_t);
    uint8_t *npc = *(uint8_t **)(gobj + 0x1c);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, &pathInfo);
    if (npc != 0 && (*(uint32_t *)npc & 0x80)) {
        npcPos = **(V4 **)(gobj + 0xc);
        if ((int32_t)((*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8) + 0x24) >> 23) & 3) > 0) {
            NPCScreamPlay(*(int16_t *)(gobj + 2));
        }
        if ((*(int16_t **)(gobj + 0x18))[4] > 0 && *(int16_t *)(gobj + 2) != gTaserGobjID[0]) {
            SF_SCRATCHPAD_CALL1(func_8008132C, gobj);
            SF_SCRATCHPAD_CALL1(NPCAim, gobj);
        } else if (*(uint32_t *)(npc + 0xc) & 0x2000) {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (!(*(uint32_t *)(ai + 0x24) & 0x400000) && (*(int16_t **)(gobj + 0x18))[7] != 0x59
                && !(*(uint32_t *)npc & 4)) {
                if (*(uint16_t *)(gobj + 2) & 4) {
                    *(int16_t *)(ai + 0x2e) = -1;
                }
                if (*(int16_t *)(ai + 0x2e) >= 0) {
                    int32_t flag = 0;
                    int32_t a = (rcos(*(int16_t *)(ai + 0x2e)) + 0x1000) >> 5;
                    C3 col;
                    if (a >= 0xff) a = 0xff;
                    if (*(int16_t *)(ai + 0x2e) < 0xfc0) {
                        if (*(int16_t *)(ai + 0x2e) < 0x801) {
                            col.r = a;
                            flag = 1;
                            *(int16_t *)(ai + 0x2e) += 0x80;
                        } else {
                            col.r = 0;
                            *(int16_t *)(ai + 0x2e) += 0x40;
                            a = a * tbl[*(uint16_t *)(gobj + 2) & 3] >> 8;
                        }
                        col.g = col.b = a;
                        ShadowSetColor(gobj, &col, flag);
                    }
                }
            }
        }
        if (*(uint32_t *)npc & 2) {
            NPCPutFireOnNPCMove(*(int16_t *)(gobj + 2));
        }
        {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (ai[0x37] < 0xff) ai[0x37]++;
        }
    }
}

/* SF3 unit: npc_obj_dispatch | NPCObjDispatch */
#include <stdint.h>
#include "sf3/scratchpad.h"

#ifdef SF_PS1_MATCHING
/* FORCED (scratch_call_asm): retail runs NPCDeactivate on the scratchpad stack with the argument move and the call
   inside the switch sequence (move a0; jal; nop - C would put the move in the jal delay slot). */
#define NPC_DEACTIVATE_ON_SCRATCHPAD(gobjId)                                    \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                     \
                      "move $4, %0\n\tjal NPCDeactivate\n\t"                 \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                            \
                      : : "r" (gobjId)                                         \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9",  \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",       \
                        "$25", "$31", "memory")
#else
#define NPC_DEACTIVATE_ON_SCRATCHPAD(gobjId) NPCDeactivate(gobjId)
#endif

/*
 * NPCObjDispatch (MAIN 0x80084A48, 2,636 bytes): message handler of the NPC game objects.
 * Messages: 2 init (NPCDispatchInit), 4 deactivate (on the scratchpad stack), 5 activate, 9 action, 12 damage,
 * 24 heard sound / path command / fall, 30 stop XA, 39 save state, 40 restore state (39-entry jump table at
 * 0x8010D5A8). Written for SF3 from the retail disassembly; logic follows the SF2 twin (sf2_npc_obj_dispatch.c,
 * which is register/asm forced and was not copied). SF3 differs from SF2 in the save/restore records.
 *
 * FORCED (see the config row's forced_match; best natural form: size-exact, 69 aligned diff lines, r18 od6.c):
 *   1 frame record 'frame' for the address-taken locals (retail slots mode 16, path 20, pos 24, fallPos 40,
 *     pathMode 56) - gcc reuses block-scope slots and allocates aggregates before address-taken scalars;
 *   2 its unused 12-byte tail (retail frame 104 bytes);
 *   3 scratch_call_asm: NPCDeactivate is called inside the scratchpad stack switch (move/jal/nop/restore);
 *   4 'cleared' single-use temporary + 5 empty asm barrier in the save-record branch (schedules the
 *     '& ~0x20' ahead of the three bitfield masks);
 *   6 'slot' single-use temporary (keeps the generatorSlotID load first);
 *   7 the save record written through a uint32_t view in the generator branch (it is typed NpcSave elsewhere);
 *   8 npc->ai re-read while 'ai' holds it (5 sites), 9 npc->id re-read while 'id' holds it,
 *   10 msg->data1 re-read while 'save' holds it (restore generator branch).
 */

typedef struct NpcVec {
    int32_t x, y, z, pad;
} NpcVec;

typedef struct NpcPathPoint {
    int16_t x, y, z;
    int16_t pad[3];
} NpcPathPoint;

typedef struct NpcFallInfo {
    uint8_t unknown00[0x40];
    uint32_t flags;
    NpcVec position;
    NpcVec previous;
} NpcFallInfo;

typedef struct NpcMotion {
    NpcVec position;
    uint8_t unknown10[0x102 - 0x10];
    uint8_t fallState;
    uint8_t unknown103[0x158 - 0x103];
    NpcFallInfo *fall;
} NpcMotion;

typedef struct NpcFrameHolder {
    uint8_t unknown00[0xC];
    void *frame;
} NpcFrameHolder;

typedef struct NpcCasState {
    uint8_t unknown00[0xC];
    uint8_t action;
} NpcCasState;

typedef struct NpcHealth {
    uint8_t unknown00[8];
    int16_t health;
} NpcHealth;

typedef struct NpcWeaponState {
    uint8_t unknown00[0x24];
    unsigned : 4;
    unsigned aimState : 4;
    unsigned : 14;
    unsigned silent : 1;
    unsigned : 9;
} NpcWeaponState;

typedef struct NpcAiState {
    unsigned pathMode : 4;
    unsigned pathDirection : 2;
    unsigned : 7;
    unsigned stopped : 1;
    unsigned reverse : 1;
    unsigned : 1;
    unsigned timer : 16;
} NpcAiState;

typedef struct NpcAiFlags {
    uint32_t flags;
    uint32_t flags2;
} NpcAiFlags;

typedef struct NpcAi {
    NpcAiFlags f;
    NpcWeaponState *weapon;
    NpcAiState state;
    uint16_t pathStart;
    uint8_t point;
    uint8_t unknown13;
    uint8_t extra[4];
} NpcAi;

typedef struct NpcGobj {
    uint8_t flags0;
    uint8_t unknown01;
    int16_t id;
    uint8_t unknown04[4];
    NpcFrameHolder *anim;
    NpcMotion *motion;
    NpcCasState *cas;
    uint8_t unknown14[4];
    NpcHealth *health;
    NpcAi *ai;
    uint8_t unknown20[7];
    uint8_t flags27;
} NpcGobj;

typedef struct NpcGenInfo {
    uint8_t generator;
    uint8_t path;
    uint8_t variant;
    uint8_t unknown03;
} NpcGenInfo;

typedef struct NpcSaveBits {
    unsigned pathStart : 16;
    unsigned pathMode : 4;
    unsigned pathDirection : 2;
    unsigned reverse : 1;
    unsigned : 1;
    unsigned point : 8;
} NpcSaveBits;

typedef union NpcGenData {
    uint32_t word;
    NpcGenInfo info;
} NpcGenData;

typedef struct NpcSave {
    NpcAiFlags f;
    union {
        NpcSaveBits bits;
        NpcGenInfo gen;
        uint32_t word;
    } u;
    union {
        uint8_t extra[4];
        int32_t pathInfo;
    } v;
} NpcSave;

typedef struct NpcMessage {
    uint16_t id;
    uint16_t unknown02;
    int32_t data0;
    int32_t to;
    void *data1;
} NpcMessage;

typedef struct NpcObjectInfo {
    uint8_t unknown00[0x18];
    int32_t x, y, z;
    uint8_t unknown24[0x4C - 0x24];
} NpcObjectInfo;

typedef struct NpcPlayerInfo {
    uint8_t unknown00[2];
    int16_t id;
} NpcPlayerInfo;

extern NpcGobj **gGobjArray;
extern NpcObjectInfo *gameObjectsInfo;
extern NpcPlayerInfo *gPlayerInfo, *gPlayer2Info;
extern uint8_t gMultiPlayerFlag, npcDeathfallScreamFlag, NPCNumActive;
extern int16_t msggameDamageSenderID, generatorSlotID;
extern NpcGenData genData[];
extern uint8_t *generatorInfo;
extern NpcPathPoint *pathInfo;
extern void (*sf3_npc_hook_first)(NpcGobj *);
extern void (*sf3_npc_hook_third)(NpcGobj *);
extern void NPCDoAction(NpcGobj *);
extern void NPCDoDamage(NpcGobj *);
extern void NPCDispatchInit(NpcGobj *);
extern void NPCSetHearSound(NpcGobj *, int32_t);
extern void NPCDeactivate(int32_t);
extern void NPCActivate(int32_t);
extern void npcCrouchRelease(NpcGobj *);
extern void CASRequestAction(int32_t, int32_t);
extern void SysPlaySong(int32_t, int32_t, NpcGobj *, int32_t);
extern void SysStopGobjXA(int32_t);
extern int32_t NPCCreateGenerator(uint8_t *, int32_t, int32_t, int32_t);
extern void LevelGetPathInfo(int32_t, int32_t *, NpcPathPoint **);
extern void EGSFrameSetPosition(void *, int32_t, NpcVec *);
extern void EGSFrameUpdateHierarchy(void *);

void NPCObjDispatch(NpcMessage *msg)
{
    NpcGobj *npc = gGobjArray[msg->to];
    NpcAi *ai = npc->ai;
    int32_t id = npc->id;
    int32_t argument;
    uint32_t pathData;
    /* FORCED (1, 2): one frame record for the address-taken locals in the retail slot order, plus its unused
       12-byte tail (retail frame is 104 bytes). */
    struct {
        int32_t mode;
        NpcPathPoint *path;
        NpcVec pos;
        NpcVec fallPos;
        int32_t pathMode;
        int32_t unused[3];
    } frame;
    uint32_t flags;

    switch (msg->id) {
    case 9:
        if (!(npc->flags27 & 2)) {
            if ((ai->f.flags2 & 0x40000) && sf3_npc_hook_first)
                sf3_npc_hook_first(npc);
            NPCDoAction(npc);
        }
        ai->f.flags &= ~0x4000;
        break;
    case 12:
        msggameDamageSenderID = msg->data0;
        if ((ai->f.flags2 & 0x40000) && sf3_npc_hook_third)
            sf3_npc_hook_third(npc);
        NPCDoDamage(npc);
        break;
    case 24:
        flags = ai->f.flags;
        if (!(flags & 0x80))
            break;
        argument = (int32_t)msg->data1;
        if (msg->data0 == gPlayerInfo->id || (gMultiPlayerFlag && msg->data0 == gPlayer2Info->id)) {
            if (flags & 1)
                break;
            if (argument == 1)
                ai->f.flags = flags | 0x04000000;
            /* FORCED (8): npc->ai re-read here and below (retail reloads it from the gobj) */
            if ((ai->f.flags2 & 0x200000) && npc->ai->weapon->aimState >= 4)
                break;
            NPCSetHearSound(npc, 5);
        } else if (msg->data0 == id && (ai->f.flags2 & 0x400)) {
            if (argument != 666) {
                LevelGetPathInfo(id, &frame.mode, &frame.path);
                ai->point = argument;
                npc->ai->f.flags |= 0x20800000;
                npc->ai->f.flags &= 0xE7FCFFFF;
                npcCrouchRelease(npc);
                npc->ai->extra[1] = 255;
                ai->f.flags2 &= ~0x400;
                CASRequestAction(id, 115);
            } else {
                NpcFallInfo *fall;

                npc->motion->fallState = 3;
                frame.pos = npc->motion->position;
                frame.pos.y -= 16;
                fall = npc->motion->fall;
                fall->flags = (fall->flags | 0x40) & ~0x80;
                fall->position = frame.pos;
                fall->previous = frame.pos;
            }
            if (npc->cas->action == 6 || argument == 666)
                CASRequestAction(id, 89);
        } else if (argument == 666 && npc->motion->fallState == 5) {
            NpcFallInfo *fall;

            npc->motion->fallState = 3;
            frame.fallPos = npc->motion->position;
            frame.fallPos.y -= 16;
            fall = npc->motion->fall;
            fall->flags = (fall->flags | 0x40) & ~0x80;
            fall->position = frame.fallPos;
            fall->previous = frame.fallPos;
            if (!npc->ai->weapon->silent)
                SysPlaySong(0, 8, npc, 0);
        }
        break;
    case 4:
        NPC_DEACTIVATE_ON_SCRATCHPAD(id);
        break;
    case 5:
        NPCActivate(id);
        break;
    case 30:
        if ((ai->f.flags & 0x80) && (int32_t)ai->f.flags2 < 0 && (ai->f.flags & 2)) {
            SysStopGobjXA(npc->id); /* FORCED (9): re-read, retail lh 2(gobj) */
            npcDeathfallScreamFlag = 0;
            ai->f.flags2 &= 0x7FFFFFFF;
        }
        ai->state.stopped = 1;
        break;
    case 39: {
        uint32_t newFlags;

        if (npc->health->health <= 0)
            break;
        if (ai->point == 255) {
            if (!(ai->f.flags & ~0x200) && !(ai->f.flags2 & 0xFFFE7FFF))
                break;
            ai->point = 0;
        }
        newFlags = (ai->f.flags & ~0x10) | 8;
        ai->f.flags = newFlags;
        if (newFlags & 4) {
            if (newFlags & 0x80) {
                int32_t slot = id - generatorSlotID; /* FORCED (6) */

                /* FORCED (7): the save record written as words */
                ((uint32_t *)msg->data1)[0] = newFlags;
                ((uint32_t *)msg->data1)[1] = ai->f.flags2;
                ((uint32_t *)msg->data1)[2] = genData[slot].word;
                ((uint32_t *)msg->data1)[3] = ai->state.pathDirection | (ai->point << 8);
            }
        } else {
            uint32_t cleared = newFlags & ~0x20; /* FORCED (4) */
            NpcSave *save;

            __asm__ volatile (""); /* FORCED (5): scheduling barrier */
            save = (NpcSave *)msg->data1;
            ai->f.flags = cleared | ((npc->flags27 & 1) << 5);
            save->f = ai->f;
            save->u.bits.pathMode = ai->state.pathMode;
            save->u.bits.reverse = ai->state.reverse;
            save->u.bits.pathDirection = ai->state.pathDirection;
            save->u.bits.pathStart = ai->pathStart;
            save->u.bits.point = ai->point;
            save->v.extra[0] = ai->extra[0];
            save->v.extra[1] = ai->extra[1];
            save->v.extra[2] = ai->extra[2];
            save->v.extra[3] = ai->extra[3];
        }
        ai->f.flags &= ~8;
        break;
    }
    case 40: {
        uint32_t saved;

        saved = ((NpcSave *)msg->data1)->f.flags;
        if (saved) {
            if (!(saved & 8))
                break;
            if (saved & 0x10)
                npc->flags0 |= 0x20;
            else
                npc->flags0 &= ~0x20;
            if ((saved & 4) && id >= 0) {
                NpcSave *save = (NpcSave *)msg->data1;

                pathData = save->v.pathInfo;
                if (save->u.gen.generator != 255
                    && NPCCreateGenerator(generatorInfo + save->u.gen.generator * 16, id, save->u.gen.path,
                                          save->u.gen.variant)) {
                    /* FORCED (10): msg->data1 re-read (retail reloads it from the message) */
                    ai->f.flags = ((NpcSave *)msg->data1)->f.flags;
                    ai->f.flags2 = ((NpcSave *)msg->data1)->f.flags2;
                    genData[id - generatorSlotID].info = save->u.gen;
                    ai->point = pathData >> 8;
                    ai->state.pathDirection = pathData & 3;
                    if (ai->f.flags2 & 0x400)
                        ai->f.flags2 |= 0x08000000;
                    ai->state.timer = 2400;
                    NPCNumActive++;
                }
            } else {
                NpcSave *save = (NpcSave *)msg->data1;

                ai->f = save->f;
                ai->state.pathMode = save->u.bits.pathMode;
                ai->state.reverse = save->u.bits.reverse;
                ai->state.pathDirection = save->u.bits.pathDirection;
                ai->pathStart = save->u.bits.pathStart;
                ai->point = save->u.bits.point;
                ai->extra[0] = save->v.extra[0];
                ai->extra[1] = save->v.extra[1];
                ai->extra[2] = save->v.extra[2];
                ai->extra[3] = save->v.extra[3];
                if (ai->f.flags & 0x20)
                    npc->flags27 |= 1;
                ai->f.flags &= ~8;
            }
            LevelGetPathInfo(id, &frame.pathMode, &pathInfo);
            if (ai->point) {
                frame.pos.x = pathInfo[ai->point].x;
                frame.pos.y = pathInfo[ai->point].y;
                frame.pos.z = pathInfo[ai->point].z;
                gameObjectsInfo[id].x = frame.pos.x;
                gameObjectsInfo[id].y = frame.pos.y;
                gameObjectsInfo[id].z = frame.pos.z;
                EGSFrameSetPosition(npc->anim->frame, 0, &frame.pos);
                EGSFrameUpdateHierarchy(npc->anim->frame);
            }
            if (ai->state.pathDirection)
                ai->state.pathDirection = 2;
            ai->f.flags &= ~0x80;
        } else if (npc->health->health <= 0) {
            npc->health->health = -1;
            npc->flags27 |= 2;
        }
        break;
    }
    case 2:
        NPCDispatchInit(npc);
        break;
    }
}

/* SF3 unit: npc_pick_aimer | NPCPickAimer */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcpick_aimer.c; names from the SF2 SYPHON.MAP. */

void NPCPickAimer(int id, int distance)
{
    struct winfo { int pad[3]; unsigned int pad2 : 27; unsigned int kind : 3; int pad3[5]; };
    struct oinfo { char pad[36]; unsigned short weapon : 6; char pad2[38]; };
    struct npcflags { char pad[38]; unsigned short count : 5; };
    extern short aimID;
    extern uint8_t **gobjFar[] __asm__("gGobjArray+0");
    extern struct oinfo *infoFar[] __asm__("gameObjectsInfo+0");
    extern struct winfo gWeaponInfo[];
    uint8_t **gobjs = gobjFar[0];
    uint8_t *g = gobjs[id];
    uint8_t *ai = *(uint8_t **)(g + 28);
    int range = 1024;

    if (aimID >= 0) {
        uint8_t *other = gobjs[aimID];
        if ((*(uint32_t *)(ai + 4) & 0x10000000)
            && !(*(uint32_t *)(*(uint8_t **)(other + 28) + 4) & 0x10000000)) {
            aimID = id;
        }
    }
    if (aimID < 0) {
        if (((struct npcflags *)*(uint8_t **)(*(uint8_t **)(g + 28) + 8))->count > 0) {
            aimID = id;
        }
    }
    if (id == aimID) {
        range = 8192;
    }
    if (gWeaponInfo[infoFar[0][*(short *)(g + 2)].weapon].kind == 2) {
        range = 819;
    }
    if (range >= distance) {
        *(uint32_t *)ai |= 0x800;
    } else {
        *(uint32_t *)ai &= ~0x800;
    }
}

/* SF3 unit: npcaim | NPCAim */
#include "sf3/recovered.h"

/* NPCAim: SYPHON.MAP name. Points an NPC's aim animation: in scripted-aim mode (+4 bit 19) at its path point or aim
 * object, otherwise (when gobj bit 8 is set) at its target - the player position, the LOS override point
 * (mLosOverride) or the target's model/bone position - via AnimateGobjRequestAim. */
void NPCAim(uint8_t *gobj)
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
    extern uint8_t *pathInfo;
    extern int16_t aimID;
    extern int32_t mLosOverride[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern void LevelGetPathInfo(int16_t id, int32_t *count, uint8_t **points);
    extern void AnimateGobjRequestAim(uint8_t *gobj, int32_t *pos, int a, int b, int c, int d, int type);
    uint8_t *ai = *(uint8_t **)(gobj + 28);
    int target = **(int16_t **)(gobj + 20);
    int32_t pos[3];
    int32_t count[2];
    int32_t tpos[3];

    if ((*(uint32_t *)(ai + 4) & 0x80000) && !(*(uint32_t *)(ai + 12) & 0x30)) {
        if (*(int16_t *)(ai + 16) < 0) {
            if ((*(uint32_t *)ai & 0x100) && ai[20] != 255) {
                LevelGetPathInfo(*(int16_t *)(gobj + 2), count, &pathInfo);
                pos[0] = *(int16_t *)(pathInfo + ai[20] * 12 + 0);
                pos[1] = *(int16_t *)(pathInfo + ai[20] * 12 + 2);
                pos[2] = *(int16_t *)(pathInfo + ai[20] * 12 + 4);
            } else {
                *(uint32_t *)(ai + 4) &= ~0x80000;
                return;
            }
        } else {
            uint8_t *other = (uint8_t *)gGobjArray[*(int16_t *)(ai + 16)];
            uint8_t *model = *(uint8_t **)(other + 8);

            if ((*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) && *(int32_t *)(other + 12) && !(model[8] & 0x10) && *(int32_t ***)(model + 24)) {
                int32_t *m = **(int32_t ***)(model + 24);
                pos[0] = m[5];
                pos[1] = m[6];
                pos[2] = m[7];
                pos[1] = -pos[1] - 8;
            } else {
                int32_t *m = *(int32_t **)(*(uint8_t **)(other + 8) + 12);
                pos[0] = m[5];
                pos[1] = m[6];
                pos[2] = m[7];
                pos[1] = -pos[1];
            }
        }
        AnimateGobjRequestAim(gobj, pos, 0, 0, 1, 0, 3);
        return;
    }
    if (target < 0)
        return;
    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 8)) {
        int type = 7;
        int none = 0;
        int32_t *aim;
        int weapon;
        uint8_t *tg = (uint8_t *)gGobjArray[target];

        if ((**(uint32_t **)(gobj + 20) & 0x20000)
            || !(target == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info[0] + 2)))) {
            if ((target == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info[0] + 2)))
                && mLosOverride[3] >= 0
                && (*(uint8_t **)(gobj + 28) == 0 || (*(uint32_t *)(*(uint8_t **)(gobj + 28) + 12) & 0x30) || mLosOverride[3] > 0)) {
                tpos[0] = mLosOverride[0];
                tpos[1] = mLosOverride[1];
                tpos[2] = mLosOverride[2];
            } else {
                uint8_t *model = *(uint8_t **)(tg + 8);

                if ((*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) && *(int32_t *)(tg + 12) && !(model[8] & 0x10) && *(int32_t ***)(model + 24)) {
                    int32_t *m = **(int32_t ***)(model + 24);
                    tpos[0] = m[5];
                    tpos[1] = m[6];
                    tpos[2] = m[7];
                    tpos[1] = -tpos[1] - 8;
                } else {
                    int32_t *m = *(int32_t **)(*(uint8_t **)(tg + 8) + 12);
                    tpos[0] = m[5];
                    tpos[1] = m[6];
                    tpos[2] = m[7];
                    tpos[1] = -tpos[1];
                }
            }
            aim = tpos;
        } else {
            if (!(*(uint32_t *)(ai + 4) & 0x1000))
                none = 1;
            aim = *(int32_t **)(*(uint8_t **)(gobj + 28) + 8);
        }
        if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
            weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
        else
            weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3f;
        if (weapon == 0)
            type = 3;
        if (!none)
            AnimateGobjRequestAim(gobj, aim, 0, 0, gobj[2] & 1, *(int16_t *)(gobj + 2) != aimID, type);
        else
            AnimateGobjRequestAim(gobj, 0, 0, 1, gobj[2] & 1, *(int16_t *)(gobj + 2) != aimID, type);
    }
#undef BIT_ARRAY_TEST
}



/* SF3 unit: los_override | LOSOverride */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_losoverride.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void LOSOverride(int *position, int value)
{
    extern int mLosOverride[];
    if (position) {
        mLosOverride[0] = position[0];
        mLosOverride[1] = position[1];
        mLosOverride[2] = position[2];
    }
    mLosOverride[3] = value;
}

/* SF3 unit: npc_drop_pickup_stuff | NPCDropPickupStuff */
#include "sf3/recovered.h"

/* NPCDropPickupStuff: SYPHON.MAP name by position (follows LOSOverride/LOSGetOverrideFlag as in SF2; SF2 368 bytes,
 * SF3 332). Makes gobj 'index' drop what it carries: an object without a pickup kind (low 6 bits of its object-info
 * word +36) only drops when it is one of the two players, or it is not class 65 and has flag 0x4000. A grenade carrier
 * (kind 31/32) first frees its grenade and gets its pickup kind back from its weapon (+28 -> +24); then WeaponDrop runs
 * and the weapon anim's bits 16-20 (+36 of the anim at weapon +8) are cleared. Field names are guesses. */
typedef struct {
    uint8_t pad[36];
    uint16_t pickup : 6;
    uint16_t bits6 : 8;
    uint16_t canDrop : 1;
    uint16_t bit15 : 1;
    uint8_t pad2[4];
    uint8_t cls;
    uint8_t pad3[33];
} SfGameObjectInfo;
extern uint8_t *gPlayer1Gobj __asm__("gPlayerInfo");
extern uint8_t *gPlayer2Gobj __asm__("sf_gPlayer2Info");
extern void npcFreeGrenade(uint8_t *npc);
extern void WeaponReplace(uint8_t *gobj);
extern void WeaponDrop(uint8_t *gobj, int32_t flag);

#define GOBJ_INFO(g) ((SfGameObjectInfo *)(*(int16_t *)((g) + 2) * 76 + (uintptr_t)gameObjectsInfo))

static inline int32_t iNPCMayDropStuff(uint8_t *gobj, SfGameObjectInfo *info)
{
    int16_t drop = 0;

    if (gobj == gPlayer1Gobj || gobj == gPlayer2Gobj)
        drop = 1;
    else if (info->cls != 65 && info->canDrop)
        drop = 1;
    return drop;
}

void NPCDropPickupStuff(int32_t index)
{
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[index];
    SfGameObjectInfo *info = GOBJ_INFO(gobj);
    int32_t kind = info->pickup;

    if (kind == 0 && !iNPCMayDropStuff(gobj, info))
        return;
    if ((uint32_t)(kind - 31) < 2) {
        npcFreeGrenade(gobj);
        GOBJ_INFO(gobj)->pickup = *(uint8_t *)(*(uint8_t **)(gobj + 28) + 24);
        WeaponReplace(gobj);
    }
    WeaponDrop(gobj, 1);
    *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= 0xFFE0FFFF;
}
/* SF3 unit: npc_take_shot | NPCTakeShot */
#include "sf3/recovered.h"

/* NPCTakeShot (SF3 retail MAIN 0x80086388, 1,376 bytes; SF2 0x8007FF3C; SYPHON.MAP name). Fresh C from the SF3 retail disassembly
   (claude match-ovl rounds 15-17, 21). Consumes a scheduled NPC shot: sniper-range and fire-rate gates, flinch/hold tests on the gobj
   bits, shot sound and first-seen, burst countdown and refire delay, round use, hit roll (sf_func_8004F2F8), shot message, gun flash,
   and on a hit DamageGOBJ with the weapon's near/far damage (1022 = -2) by range.
   FORCED (5 constructs, all in the near/far damage block, the SF2 matcher D iPlayerShoot recipe): the r register hint, the two (int16_t)
   casts on the bitfield loads, the single-use ext conversion temporary and the empty asm use of d; publisher r11 adds the goto unhurt
   into the far arm (with the '!=' far test). Best natural form 3 words off
   (r15 tsV: per-arm inline damage helper). */
void NPCTakeShot(uint8_t *npc, int32_t range)
{
    typedef struct {
        uint16_t flags;
        int8_t sound;
        uint8_t pad3[3];
        int16_t effect;
        unsigned :6, damage:10, farDamage:10, :6;
        uint32_t padc, color;
        uint8_t rest[16];
    } Item;
    typedef struct { uint32_t flags, :16, burst:5, :11; } Burst;
    extern uint8_t *gPlayerInfo, *gPlayer2Info, *gLevData2;
    extern uint32_t gExeTick;
    extern Item gWeaponInfo[] __asm__("gWeaponInfoFlags");
    extern int32_t WeaponGetPlayerFireRate(int32_t weapon);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t position, int32_t volume);
    extern void NPCSetLOSFirstSeen(uint8_t *npc, int32_t seen);
    extern void WeaponSubRound(uint8_t *gobj, int32_t count);
    extern int32_t sf_func_8004F2F8(uint8_t *npc, int32_t a, int32_t b);
    extern void EGSAnimGunFlash2(uint8_t *anim, int32_t b, uint32_t color);
    extern void SysSoundSetShootingExciteLevel(void);
    extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);
    extern int rand(void);
    extern void CASRequestAction(int32_t, int32_t);
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define W(p, n) (*(uint32_t *)((p) + (n)))
#define H(p, n) (*(int16_t *)((p) + (n)))
#define ID(o) H(o, 2)
#define WEAPON(o) ((o) == gPlayerInfo || (o) == gPlayer2Info \
    ? (int32_t)W(PTR(o, 32), 228) : *(uint16_t *)(gameObjectsInfo + 76 * ID(o) + 36) & 63)
#define BIT_TEST(p, n) ({                              \
        uint32_t *bits_ = (uint32_t *)(p);             \
        int32_t index_ = (n);                          \
        int32_t word_;                                 \
        uint32_t mask_;                                \
        uint32_t tag_ = (uint32_t)bits_ & 3;           \
        if (tag_) {                                    \
            index_ += tag_ << 3;                       \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        }                                              \
        word_ = index_ >> 5;                           \
        mask_ = 1 << (index_ & 31);                    \
        bits_[word_] & mask_; })
    uint8_t *aim = PTR(npc, 20);
    uint8_t *state = PTR(npc, 28);
    uint8_t *weapon = PTR(state, 8);
    int32_t kind = WEAPON(npc);
    int32_t distance;
    int32_t hit;
    uint8_t *flags;

    if (kind == 24 && !(W(aim, 0) & 0x20000)) {
        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)PTR(npc, 12), (int32_t *)(aim + 92), &distance);
        if (distance <= 640)
            return;
    }
    if (weapon[56] || !GameSysIsTime(W(PTR(PTR(npc, 28), 8), 28), WeaponGetPlayerFireRate(kind)))
        return;
    flags = PTR(npc, 16);
    if (BIT_TEST(flags, 29) && !(W(state, 4) & 0x20000000))
        return;
    if (!BIT_TEST(flags, 8) && H(PTR(npc, 24), 8) > 0 && flags) {
        CASRequestAction(ID(npc), 43);
        weapon[56] = 10;
        return;
    }
    W(PTR(PTR(npc, 28), 8), 28) = gExeTick;
    NPCSoundGobj(2, ID(npc), 0, 32000);
    if (!(W(aim, 0) & 0x80000) && H(PTR(npc, 24), 8) > 0)
        NPCSetLOSFirstSeen(npc, 1);
    ((Burst *)(weapon + 32))->burst--;
    if (((Burst *)(weapon + 32))->burst <= 0) {
        weapon[56] = WeaponGetPlayerFireRate(WEAPON(npc)) + (((rand() & 31) + 20) >> gLevData2[20]);
        W(state, 0) &= ~0x1000000;
    }
    WeaponSubRound(npc, 0);
    hit = sf_func_8004F2F8(npc, 0, 0);
    SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID(npc) | 0xf0000, 0, 0, 0);
    CASRequestAction(ID(npc), 22);
    EGSAnimGunFlash2(PTR(npc, 8), 2, gWeaponInfo[kind].color);
    SysSoundSetShootingExciteLevel();
    if (hit) {
        uint8_t *target = (uint8_t *)gGobjArray[H(PTR(npc, 20), 0)];
        int32_t damage;
        int32_t ext;
        int32_t d;
        register int32_t r asm("$2"); /* FORCED: register hint - r/damage in v0 */
        int32_t type;
        if (range > 1920)
            range = 1920;
        type = WEAPON(npc);
        if (range <= 960) {
            d = (int16_t)gWeaponInfo[type].damage; /* FORCED: no-op cast - keeps the bitfield extract out of d */
            if (d == 1022)
                goto unhurt; /* FORCED: goto into the far arm's else to share r = -2 (r = -2 in both arms / '== 1022' far test not exact) */
            damage = d;
        } else {
            d = (int16_t)gWeaponInfo[type].farDamage; /* FORCED: no-op cast */
            if (d != 1022) {
                r = d;
            } else {
            unhurt:
                r = -2;
            }
            damage = r;
        }
        ext = (int16_t)damage; /* FORCED: single-use temporary - places the asm below the sll/sra */
        __asm__ volatile ("" : : "r"(d)); /* FORCED: empty asm use - near d must not die in 'damage = d' */
        DamageGOBJ(ID(npc), ID(npc), ID(target), ext,
                   gWeaponInfo[*(uint16_t *)(gameObjectsInfo + 76 * ID(npc) + 36) & 63].effect);
    }
#undef BIT_TEST
#undef WEAPON
#undef ID
#undef H
#undef W
#undef PTR
}
/* SF3 unit: npc_do_shooting_schedule | NPCDoShootingSchedule */
/* NPCDoShootingSchedule: ported from SF2 src/recovered/sf2_sweep_round4.c (NPCDoShootingSchedule, SF2 0x80084354, 1044 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin. */
#include "sf2/recovered.h"

/* Ends at NPCProcessLos, as NPCDoShootingSchedule does in the January 17
 * prototype map. Steps through the five-entry shooting schedule and asks the
 * first eligible NPC to take a shot through func_80083DA8. */
void NPCDoShootingSchedule(void) {
    typedef struct { uint16_t lo : 5; uint16_t hi : 11; } Cnt5_;
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })
    typedef struct { int32_t a; int32_t b; } Pair_;
    extern uint8_t D_8011F844;
    extern int16_t aimID;
    extern int32_t D_801348DC[];
    extern int16_t taser_a[] __asm__("gTaserGobjID");
    extern uint8_t d6cc_a[] __asm__("D_8011F6CC");
    extern uint8_t radio_a[] __asm__("gPlayerRadioFlag");
    extern uint8_t multi_a[] __asm__("gMultiPlayerFlag");
    extern uint8_t *p1_a[] __asm__("gPlayerInfo");
    extern uint8_t *p2_a[] __asm__("sf_gPlayer2Info");
    extern uint32_t tick_a[] __asm__("gExeTick");
    extern uint8_t **gobjs_a[] __asm__("gGobjArray");
    extern uint8_t *info_a[] __asm__("gameObjectsInfo");
    extern void func_80083DA8(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    int32_t i;
    int32_t id;
    uint8_t *g;
    uint8_t *c;
    uint8_t *p;
    int32_t k;
    int16_t h;
    uint8_t *q;
    int32_t n;
    Pair_ s;

    for (i = 4; i != -1; i--) {
        if (++D_8011F844 >= 5) {
            D_8011F844 = 0;
        }
        id = D_801348DC[D_8011F844];
        if (id < 0) {
            continue;
        }
        g = gobjs_a[0][id];
        c = *(uint8_t **)(g + 0x1C);
        if ((**(int16_t **)(g + 0x14) >= 0 || (*(int32_t *)c & 0x01000000) || *(int16_t *)(g + 2) == taser_a[0])
            && !(*(int32_t *)(c + 0xC) & 0x2000)
            && (*(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F)
            && (*(int32_t *)(c + 0xC) & 0xF) != 1) {
            s = *(Pair_ *)c;
            if ((*(int32_t *)c & 0x800)
                && (*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 0x40000)
                && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x30) == 0
                && *(uint8_t *)(*(uint8_t **)(g + 0x10) + 0xC) != 0xC
                && (p = *(uint8_t **)(g + 0x14), *(int16_t *)(p + 0x3E) > 0 || *(int16_t *)(p + 0x42) >= 0
                    || (k = *(int32_t *)(*(uint8_t **)(g + 0x1C) + 0xC) & 0xF) == 3 || (k == 2 && (*(int32_t *)p & 0x20000))
                    || (**(int32_t **)(g + 0x1C) & 0x01000000) || tick_a[0] - *(uint32_t *)(p + 0xDC) < 0x28)) {
                if (((Cnt5_ *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x26))->lo > 0
                    && (!(s.a & 0x400) || id == aimID)) {
                    q = *(uint8_t **)(g + 0x14);
                    h = *(int16_t *)q;
                    if (h < 0 || h == *(int16_t *)(q + 0x40)) {
                        if ((d6cc_a[0] == 0 && radio_a[0] == 0)
                            || (h != *(int16_t *)(p1_a[0] + 2) && (multi_a[0] == 0 || h != *(int16_t *)(p2_a[0] + 2)))
                            || (*(int32_t *)(c + 0xC) & 0xF) == 3) {
                            func_80083DA8(g, *(int16_t *)(c + 0xE));
                        }
                    }
                }
            } else if (OBJ_FLAG(g, 8) && !(*(int32_t *)(c + 4) & 2)) {
                CASRequestAction(*(int16_t *)(g + 2), 0x2D);
            }
            return;
        }
        if (OBJ_FLAG(g, 8)) {
            CASRequestAction(*(int16_t *)(g + 2), 0x2D);
        }
    }
#undef OBJ_FLAG
}

/* SF3 unit: npc_process_los | NPCProcessLos */
/* NPCProcessLos: name from the SF2 prototype SYPHON.MAP; LOSHit layout is a guess. */
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t pad0[8];
    int32_t type;
    uint8_t pad1[60];
    uint8_t *object;
} LOSHit; /* layout guess */

extern uint32_t losSortedCount;
extern LOSHit *losHitsSorted[];

int NPCProcessLos(int self, int target, int stopOnOther)
{
    uint32_t i;
    int result = 0;

    for (i = 0; i < losSortedCount; i++) {
        LOSHit *hit = losHitsSorted[i];
        int id = (hit != NULL && (uint32_t)(hit->type - 1) < 2) ? (*(uint16_t *)(hit->object + 20) & 0x3FF) : -1;

        if (id == target) {
            result = 1;
            break;
        }
        if (hit->type != 2 && id != self) {
            if (stopOnOther) {
                break;
            }
            if (id < 0) {
                return result;
            }
        }
    }
    return result;
}

/* SF3 unit: get_sort_order | GetSortOrder */
/* GetSortOrder: name by position from the SF2 prototype SYPHON.MAP (between NPCProcessLos and NPCLosCheck). Returns 0
 * during the first ticks of a level, otherwise the LOS sort order as a short. LOSGetSortOrder (0x8009AE2C, main-b's
 * section) is named by position from the SF2 map as well. */
#include <stdint.h>
extern uint32_t gExeTick[];
extern int LOSGetSortOrder(void);

int GetSortOrder(void)
{
    if (gExeTick[0] < 5)
        return 0;
    return (int16_t)LOSGetSortOrder();
}

/* SF3 unit: npc_los_check | NPCLosCheck */
#include "sf3/main_names.h"
/* Adapted from the MIT SF2 team source src/recovered/sf2_npc_los_check.c.
 * FORCED: register hints for self and target, local aliases, scoped stack
 * temporaries, bit-test ordering, player pointer reuse and the original
 * SF_SCRATCHPAD_CALL1 for NPCLosUpdateOtherStuff. */
#include "sf2/recovered.h"
#include "sf3/scratchpad.h"

typedef struct {
    int32_t x, y, z, pad;
} LcV3;
typedef struct {
    int32_t x, y, z;
} LcT3;
typedef struct {
    int32_t x, y, z, w;
} LcV4;
typedef struct {
    int16_t m[3][3];
    int16_t pad;
    LcT3 t;
} LcMatrix;
typedef struct {
    uint8_t pad00[8];
    uint8_t b8;
    uint8_t pad09[2];
    uint8_t b11;
    LcMatrix *frame;
    uint8_t pad10[6];
    uint8_t sort;
    uint8_t pad17;
    LcMatrix **frames;
} LcModel;
typedef struct {
    uint8_t pad00[264];
    int16_t x, y, z;
} LcMove;
typedef struct {
    union {
        uint32_t w;
        struct {
            int16_t id;
            uint32_t pad16 : 1, b17 : 1, pad18 : 2, b20 : 1, b21 : 1, b22 : 1, pad23 : 9;
        } b;
    } w0;
    uint8_t pad04[60];
    int16_t h40, h42, h44, h46, h48, pad4a;
    LcV4 aim, v5c, v6c, v7c;
    uint8_t pad8c[112];
    LcV3 direction;
} LcTarget;
typedef struct {
    uint8_t pad00[8];
    int16_t hp;
} LcHealth;
typedef struct {
    uint8_t pad00[36];
    uint32_t w24;
    uint8_t pad28[4];
    int16_t h2c;
    uint8_t pad2e[9];
    uint8_t b37;
} LcAi;
typedef union {
    uint32_t w;
    struct {
        uint32_t pad0 : 21, b21 : 1, pad22 : 10;
    } b;
} LcNpcWord;
typedef struct {
    LcNpcWord f0;
    LcNpcWord f4;
    LcAi *ai;
    uint32_t w0c;
} LcNpc;
typedef struct {
    LcMatrix *frame;
    uint8_t pad04[152];
    LcModel *model;
    uint8_t pad0a0[256];
    int16_t h1a0, h1a2;
} LcCamera;
typedef struct {
    LcCamera *camera;
    uint8_t pad04[304];
    int32_t w134;
} LcCtl;
typedef struct {
    uint8_t pad000[228];
    int32_t mode;
    uint8_t pade8[16];
    LcCtl *ctl;
    uint8_t pad0fc[288];
    int32_t w21c;
    uint8_t pad220[864];
    uint8_t b580;
} LcInfo;
typedef struct LcObj {
    int16_t pad00, id;
    uint32_t pad04;
    LcModel *model;
    LcMove *move;
    uint8_t *bits;
    LcTarget *target;
    LcHealth *health;
    LcNpc *npc;
    LcInfo *info;
    uint16_t pad24;
    uint8_t state;
} LcObj;
typedef struct {
    LcObj *obj;
    uint8_t pad004[244];
    LcCtl *ctl;
    uint8_t pad0fc[1176];
} LcPlayer;
typedef struct {
    uint8_t pad00[20];
    uint16_t id;
} LcOwner;
typedef struct {
    uint32_t pad00;
    uint32_t dist;
    int32_t type;
    uint32_t pad0c;
    LcV4 normal;
    LcV4 point;
    uint8_t pad30[24];
    LcOwner *owner;
    int32_t *mat;
} LcHit;
typedef struct {
    LcV3 *from;
    LcV3 *to;
    int32_t unk08;
    int32_t gobj;
    int32_t pad10, pad14, pad18;
    uint8_t *hit;
    int32_t unk20, unk24, unk28, unk2C, unk30;
} LcP2P;
typedef struct {
    int16_t *p;
    uint8_t type;
    uint8_t pad05[15];
} LcWin;
typedef struct {
    LcV3 *from;
    int32_t pad04;
    LcObj *unk08;
    int32_t unk0C;
    LcV3 *dir;
    int32_t pad14;
    int32_t length;
    uint8_t *hit;
    LcV4 *point;
    LcV4 *normal;
    int32_t unk28;
    uint8_t *hitWindow;
    LcWin *window;
} LcRay;
typedef struct {
    uint8_t pad00[36];
    uint16_t mode;
    uint8_t pad26[4];
    uint8_t b2a;
    uint8_t pad2b[33];
} LcGameObjInfo;
typedef struct {
    uint8_t pad00[44];
    uint8_t b2c;
} LcLevData;
typedef struct {
    int32_t x, y, z, flag;
} LcLosOverride;
extern LcPlayer gPlayerInfo[];
/* FORCED: recovered.h declares these globals with different types. */
extern LcObj **lc_gGobjArray __asm__("gGobjArray");
extern LcGameObjInfo *lc_gameObjectsInfo __asm__("gameObjectsInfo");
extern LcHit *losHitsSorted[];
extern uint32_t losSortedCount;
extern int32_t gLevelGameObjCount;
extern LcLevData *gLevData2;
extern LcLosOverride mLosOverride;
extern int16_t D_801225B0, D_80122604;
extern uint8_t D_80122624, D_80122595, D_801225D0, D_80121EFC;
extern int32_t D_80121EBC, npcVisibilityDistance;
extern int32_t npcGetActive(int32_t, int32_t);
extern void NPCDeactivateGenerated(LcObj *);
extern void _LOSPoint2Point(LcP2P *);
extern void _LOSPointAlongDirection(LcRay *);
extern int32_t NPCProcessLos(int32_t, int32_t, int32_t);
extern int32_t GetSortOrder(void);
extern void NPCSetLOSFirstSeen(LcObj *, int32_t);
extern int32_t HMDLOSLoop(LcModel *);
extern void npcRequestKneel(LcObj *);
extern void npcRequestKneelRelease(LcObj *);
extern void NPCLosUpdateOtherStuff(int32_t);
extern void SysPlaySong(int32_t, int32_t, LcObj *, int32_t);
extern void NPCDoShootingSchedule(void);
static inline int32_t lcHitId(LcHit *h)
{
    return (h != 0 && (h->type == 1 || h->type == 2)) ? h->owner->id & 0x3FF : -1;
}
static inline int32_t lcTestBit(uint8_t *p, int32_t n)
{
    uint32_t *b;
    if ((uint32_t)p & 3) {
        n += ((uint32_t)p & 3) * 8;
        p = (uint8_t *)((uint32_t)p & ~3);
    }
    b = (uint32_t *)p;
    { /* FORCED: separate word, shift and mask temporaries for scheduling. */
        int32_t w = n >> 5;
        int32_t s = n & 31;
        int32_t m = 1 << s;
        return b[w] & m;
    }
}
static inline void lcPos(LcV3 *v, LcMatrix *f)
{
    v->x = f->t.x;
    v->y = f->t.y;
    v->z = f->t.z;
}
static inline void lcDir(LcV3 *v, LcMatrix *f)
{
    v->x = f->m[0][2];
    v->y = f->m[1][2];
    v->z = f->m[2][2];
}
static inline void lcSPos(LcV3 *v, LcMove *m)
{
    v->x = m->x;
    v->y = m->y;
    v->z = m->z;
}
extern void LOSInfoCreate(LcTarget *);
void NPCLosCheck(void)
{

    LcV3 dir;
    LcV3 from;
    LcV3 a;
    LcV3 b;
    int32_t done;
    int32_t tries;
    int32_t saveA;
    int32_t saveB;
    int32_t pid;
    int32_t id;
    int32_t isPlayer;
    int32_t hid;
    LcObj *player;
    LcObj *obj;

    register LcObj *self asm("$18");
    register LcTarget *target asm("$19");
    LcHit *last;
    LcHit *wlast;
    LcHit *first;
    uint32_t n;
    uint8_t hit136;
    extern int16_t sf3_level_index;

    done = 0;
    tries = 2;
    saveA = 0;
    saveB = 0;
    pid = gPlayerInfo[0].obj->id;
    if (gExeTick < 5)
        return;
    D_80121EFC = 1;
    if (D_80122624) {
        saveA = D_801225B0;
        D_801225B0 = -1;
        saveB = D_80122604;
        D_80122604 = 99;
    }

    do {
        npcGetActive(D_80122604, -1);
        id = npcGetActive(-1, 5);
        if (id < 0) {
            if (--tries == 0) {
                D_80122604 = npcGetActive(-1, -1);
                break;
            }
            if (++D_801225B0 >= 2) {
                D_801225B0 = -1;
                if (gMultiPlayerFlag)
                    D_80121EBC = !D_80121EBC;
            }
            if (gMultiPlayerFlag) {
                if (!D_80121EBC)
                    pid = gPlayerInfo[1].obj->id;
            } else
                D_80121EBC = 0;
            if ((id != gPlayerInfo[0].obj->id && !(gMultiPlayerFlag && id == gPlayerInfo[1].obj->id)) ||
                D_801225B0 == 0) {
                id = gPlayerInfo[D_80121EBC].obj->id;
                if (D_801225B0 <= 0)
                    npcGetActive(0, -1);
            } else {
                npcGetActive(0, -1);
                id = npcGetActive(-1, 5);
                if (id < 0) {
                    npcGetActive(0, -1);
                    break;
                }
            }
        }
        D_80122604 = npcGetActive(-1, -1);
        player = lc_gGobjArray[pid];
        if (player->info->b580 && player->target->w0.b.id >= 0 &&
            player->target->w0.b.id != player->target->h40) {
            id = pid;
            D_801225B0 = 0;
        }
        if (id != gPlayerInfo[0].obj->id) {
            if (gMultiPlayerFlag)
                isPlayer = id == gPlayerInfo[1].obj->id;
            else
                isPlayer = 0;
        } else
            isPlayer = 1;
        if (!gMultiPlayerFlag && isPlayer && player->info->w21c)
            continue;
        obj = lc_gGobjArray[id];
        if (!gMultiPlayerFlag &&
            !(uint8_t)EGSDisplayHMDInActiveSector((const uint8_t *)gPlayerInfo[0].ctl->camera,
                                              (const uint8_t *)obj->model) &&
            obj->npc && !(obj->npc->f4.w & 0x400)) {
            obj->target->w0.b.b17 = 0;
            obj->target->w0.b.b20 = 0;
            obj->target->w0.b.b21 = 0;
            obj->target->h48 = 25;
            obj->npc->f4.b.b21 = 0;
            if (!(obj->npc->f0.w & 4))
                continue;
            if (obj->npc->ai->b37 > 80 && sf3_level_index != 20) {
                NPCDeactivateGenerated(obj);
                continue;
            }
            if (D_801225B0 == 0)
                break;
            continue;
        }
        if (done)
            break;
        if (D_801225B0 < 0) {
            {
                LcP2P p2p;

                obj = lc_gGobjArray[id];
                if (gMultiPlayerFlag) {
                    pid = gPlayerInfo[(D_80122595 & 3) >> 1].obj->id;
                    D_80122595++;
                    player = lc_gGobjArray[pid];
                }
                lcSPos(&b, obj->move);
                b.y += 32;
                lcPos(&a, player->info->ctl->camera->frame);
                a.y = -a.y;
                if (!(obj->model->b11 & 0x20) && obj != player)
                    a.y -= 134;
                p2p.from = &a;
                p2p.to = &b;
                p2p.unk08 = 666;
                p2p.gobj = player->info->ctl->camera->h1a0;
                p2p.hit = &hit136;
                p2p.unk20 = 0;
                p2p.unk24 = 0;
                p2p.unk28 = 0;
                p2p.unk2C = 0;
                p2p.unk30 = 0;
                _LOSPoint2Point(&p2p);
                hit136 = NPCProcessLos(666, obj->id, 0);
                obj->target->w0.b.b21 = hit136;
                done = 1;
                if (obj->model == player->info->ctl->camera->model)
                    player->info->ctl->camera->h1a2 = GetSortOrder();
                else
                    obj->model->sort = GetSortOrder();
                if (hit136 == 0 && losHitsSorted[0]->dist < 128) {
                    if (obj->health->hp < 0)
                        obj->model->b11 &= ~0x20;
                } else {
                    if (!(obj->target->w0.w & 0x80000) && hit136 && !isPlayer && (obj->model->b8 & 0x40) &&
                        obj->health->hp > 0 && player->info->ctl->w134 != 17 &&
                        NPCProcessLos(666, obj->id, 1))
                        NPCSetLOSFirstSeen(obj, 1);
                    if (obj->health->hp <= 0)
                        obj->model->b11 |= 0x20;
                }
            }
        }
        if (D_801225B0 > 0) {
            {
                LcV3 c;
                LcV3 d;
                LcP2P p2p;
                uint8_t hit200;
                int32_t tid;
                int32_t cnt;
                uint32_t i;

                obj = lc_gGobjArray[id];
                tid = obj->target->w0.b.id;
                if (tid < 0 && !gMultiPlayerFlag)
                    continue;
                if (!gMultiPlayerFlag)
                    obj = lc_gGobjArray[tid];
                if (obj->state != 1 && obj->state != 2)
                    continue;
                lcPos(&d, obj->model->frames[0]);
                d.y = -d.y - 8;
                if (gMultiPlayerFlag) {
                    /* FORCED: reuse self for the other player in s2. */
                    self = gPlayerInfo[0].obj;
                    if (obj == self)
                        self = gPlayerInfo[1].obj;
                    lcPos(&c, self->info->ctl->camera->frame);
                    c.y = -c.y;
                } else {
                    lcPos(&c, player->info->ctl->camera->frame);
                    c.y = -c.y;
                }
                p2p.from = &c;
                p2p.to = &d;
                p2p.unk08 = 0;
                p2p.gobj = 0;
                p2p.hit = &hit200;
                p2p.unk20 = 0;
                p2p.unk24 = 0;
                p2p.unk28 = 0;
                p2p.unk2C = 0;
                p2p.unk30 = 0;
                _LOSPoint2Point(&p2p);
                done = 1;
                if (!hit200) {
                    cnt = 0;
                    for (i = 0; i < losSortedCount; i++) {
                        LcHit *h = losHitsSorted[i];

                        if (h->type != 2) {
                            hid = lcHitId(h);
                            if (hid < 0)
                                break;
                            if ((lc_gGobjArray[hid]->state == 1 || lc_gGobjArray[hid]->state == 2) &&
                                hid == obj->id) {
                                hit200 = 1;
                                break;
                            }
                            obj->target->h46 = hid;
                            cnt++;
                        }
                    }
                    if (cnt != 1)
                        obj->target->h46 = -1;
                }
                obj->target->w0.b.b22 = hit200;
                if (!(obj->target->w0.w & 0x80000) && hit200 && (obj->model->b8 & 0x40) &&
                    obj->health->hp > 0 &&
                    !(obj->id == gPlayerInfo[0].obj->id ||
                      (gMultiPlayerFlag && obj->id == gPlayerInfo[1].obj->id)) &&
                    player->info->ctl->w134 != 17)
                    NPCSetLOSFirstSeen(obj, 1);
            }
        } else if (D_801225B0 == 0) {
            uint8_t hit201;
            uint8_t hitWindow;
            int32_t forced;
            LcWin win;

            self = lc_gGobjArray[id];
            last = 0;
            forced = 0;
            hitWindow = 0;
            hit201 = 0;
            if (self->health->hp <= 0 && self->npc && !(self->npc->ai->w24 & 0x1F0000))
                continue;
            target = self->target;
            if (!isPlayer) {
                self->npc->f0.b.b21 ^= 1;
                if (self->target->w0.b.id != gPlayerInfo[0].obj->id &&
                    !(gMultiPlayerFlag && self->target->w0.b.id == gPlayerInfo[1].obj->id) &&
                    id != player->target->w0.b.id && (self->npc->f0.w & 0x200000))
                    forced = 1;
            }
            if (forced) {
                {
                    LcRay ray;

                    lcPos(&from, self->model->frames[0]);
                    from.y = -from.y - 8;
                    lcPos(&dir, player->model->frames[0]);
                    dir.y = -dir.y - 8;
                    dir.x -= from.x;
                    dir.y -= from.y;
                    dir.z -= from.z;
                    ray.from = &from;
                    ray.dir = &dir;
                    ray.length = 6400;
                    ray.unk08 = 0;
                    ray.unk0C = 0;
                    ray.hit = &hit201;
                    ray.point = 0;
                    ray.normal = 0;
                    ray.unk28 = 0;
                    ray.hitWindow = 0;
                    ray.window = 0;
                    _LOSPointAlongDirection(&ray);
                    if (!hit201)
                        hit201 = NPCProcessLos(id, pid, 1);
                    if (!(target->w0.w & 0x80000) && hit201 && !isPlayer && (self->model->b8 & 0x40) &&
                        self->health->hp > 0)
                        NPCSetLOSFirstSeen(self, 1);
                    target->w0.b.b20 = hit201;
                    done = 1;
                }
            } else if (!isPlayer && !(self->target->w0.w & 0x80000) && (self->npc->f0.w & 0x200000) &&
                       self->health->hp > 0) {
                LcV3 c;
                LcV3 e;

                lcPos(&e, self->model->frames[0]);
                e.y = -e.y - 8;
                lcPos(&c, player->info->ctl->camera->frame);
                c.y = -c.y;
                {
                    LcP2P p2p;
                    uint8_t hit264;

                    p2p.from = &c;
                    p2p.to = &e;
                    p2p.unk08 = 0;
                    p2p.gobj = (int32_t)self;
                    p2p.hit = &hit264;
                    p2p.unk20 = 0;
                    p2p.unk24 = 0;
                    p2p.unk28 = 0;
                    p2p.unk2C = 0;
                    p2p.unk30 = 0;
                    _LOSPoint2Point(&p2p);
                    done = 1;
                    if (!(self->target->w0.w & 0x80000) && hit264 && (self->model->b8 & 0x40) &&
                        player->info->ctl->w134 != 17)
                        NPCSetLOSFirstSeen(self, 1);
                }
            } else if (!isPlayer && (self->npc->f4.w & 0x20) && self->npc->ai->h2c != -1) {
                {
                    LcRay ray;
                    int32_t dist;

                    obj = lc_gGobjArray[self->npc->ai->h2c & 0x7FFF];
                    self->npc->f4.w &= ~0x20;
                    if (obj->npc && !(obj->npc->f0.w & 0x80))
                        continue;
                    lcPos(&from, self->model->frames[0]);
                    from.y = -from.y - 8;
                    if ((obj->state == 1 || obj->state == 2) && obj->model->frames) {
                        lcPos(&dir, obj->model->frames[0]);
                        dir.y = -dir.y - 8;
                    } else {
                        lcPos(&dir, obj->model->frame);
                        dir.y = -dir.y;
                    }
                    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&from, (int32_t *)&dir, &dist);
                    dir.x -= from.x;
                    dir.y -= from.y;
                    dir.z -= from.z;
                    ray.from = &from;
                    ray.dir = &dir;
                    ray.length = 6400;
                    ray.hit = &hit201;
                    ray.unk08 = 0;
                    ray.unk0C = 0;
                    ray.point = 0;
                    ray.normal = 0;
                    ray.unk28 = 0;
                    ray.hitWindow = 0;
                    ray.window = 0;
                    _LOSPointAlongDirection(&ray);
                    if ((hit201 || (hit201 = NPCProcessLos(id, obj->id, 1)) != 0) &&
                        dist < npcVisibilityDistance - 160) {
                        if (!(obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) || gLevData2->b2c ||
                            (self->npc->f4.w & 0x1000))
                            self->npc->ai->h2c |= 0x8000;
                    }
                    done = 1;
                }
            } else {
                int32_t tid = self->target->w0.b.id;

                if (tid >= 0 && (obj = lc_gGobjArray[tid]) != 0 && self->model->frames &&
                    (!gMultiPlayerFlag || (self->target->w0.w & 0x800000))) {
                    if ((obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) && mLosOverride.flag >= 0 &&
                        (!self->npc || (self->npc->w0c & 0x30) || mLosOverride.flag > 0)) {
                        dir.x = mLosOverride.x;
                        dir.y = mLosOverride.y;
                        dir.z = mLosOverride.z;
                    } else if ((obj->state == 1 || obj->state == 2) && obj->model->frames) {
                        lcPos(&dir, obj->model->frames[0]);
                        dir.y = -dir.y - 8;
                    } else {
                        lcPos(&dir, obj->model->frame);
                        dir.y = -dir.y;
                    }
                    lcPos(&from, self->model->frames[0]);
                    from.y = -from.y;
                    if (self->npc)
                        self->npc->f4.w |= 0x20;
                    if (self->npc && !(self->npc->f4.w & 1))
                        from.y -= 8;
                    else
                        from.y += 8;
                    done = 1;
                    dir.x -= from.x;
                    dir.y -= from.y;
                    dir.z -= from.z;
                }
                if (!done) {
                    done = 1;
                    if (self->state == 1 || self->state == 2) {
                        lcPos(&from, self->model->frames[0]);
                        from.y = -from.y - 8;
                        if (isPlayer && lcTestBit(self->bits, 25)) {
                            lcDir(&dir, player->info->ctl->camera->frame);
                            dir.y = 0;
                        } else if (lcTestBit(self->bits, 8) && lcTestBit(self->bits, 5) &&
                                   !(((uint32_t *)self->bits)[2] & 0x20) && !lcTestBit(self->bits, 24)) {
                            int16_t m[3][3];
                            LcMatrix *f = self->model->frames[8];

                            m[0][0] = f->m[0][0];
                            m[0][1] = -f->m[0][1];
                            m[0][2] = f->m[0][2];
                            m[1][0] = -f->m[1][0];
                            m[1][1] = f->m[1][1];
                            m[1][2] = -f->m[1][2];
                            m[2][0] = f->m[2][0];
                            m[2][1] = -f->m[2][1];
                            m[2][2] = f->m[2][2];
                            dir.x = m[0][1];
                            dir.y = m[1][1];
                            dir.z = m[2][1];
                            dir.x = -dir.x;
                            dir.y = -dir.y;
                            dir.z = -dir.z;
                        } else {
                            lcDir(&dir, self->model->frame);
                            dir.y = -dir.y;
                        }
                    } else {
                        lcPos(&from, self->model->frame);
                        from.y = -from.y;
                        lcDir(&dir, self->model->frame);
                        dir.y = -dir.y;
                    }
                }
                target->direction = dir;
                {
                    LcRay ray;

                    ray.from = &from;
                    ray.dir = &dir;
                    ray.length = 6400;
                    ray.hit = &hit201;
                    ray.point = &target->aim;
                    ray.normal = &target->v6c;
                    ray.hitWindow = &hitWindow;
                    ray.unk08 = self;
                    ray.unk0C = 0;
                    ray.unk28 = 0;
                    ray.window = &win;
                    _LOSPointAlongDirection(&ray);
                }
                LOSInfoCreate(target);
                first = 0;
                wlast = 0;
                hit201 = 0;
                for (n = 0; n < losSortedCount; n++) {
                    LcHit *h = losHitsSorted[n];

                    hid = lcHitId(h);
                    if (obj != 0 && hid == obj->id) {
                        last = h;
                        target->aim = last->point;
                        target->v6c = last->normal;
                        hit201 = 1;
                        last = 0;
                        for (n++; n < losSortedCount; n++) {
                            int32_t k;

                            last = losHitsSorted[n];
                            k = lcHitId(last);
                            if (k < 0 || lc_gGobjArray[k]->state != 2 || lc_gGobjArray[k]->health->hp < 0)
                                break;
                            last = 0;
                        }
                        break;
                    }
                    if (h->type == 2) {
                        if (hid >= 0 && lc_gameObjectsInfo[hid].b2a == 41)
                            wlast = h;
                        continue;
                    }
                    if (hid == id)
                        continue;
                    last = h;
                    if (hid >= 0) {
                        if (lc_gGobjArray[hid]->state == 2 && !HMDLOSLoop(lc_gGobjArray[hid]->model))
                            continue;
                    stop_hit:
                        hit201 = 0;
                        break;
                    } else {
                        int32_t mode;
                        if (self == gPlayerInfo[0].obj || self == gPlayerInfo[1].obj)
                            mode = self->info->mode;
                        else
                            mode = lc_gameObjectsInfo[self->id].mode & 63;
                        if (mode != 12)
                            goto stop_hit;
                        if (!first)
                            first = last;
                    }
                }
                if (wlast)
                    last = wlast;
                if (first)
                    last = first;
                if (last && (last->type != -1 || first)) {
                    target->v5c = last->point;
                    target->v7c = last->normal;
                    target->h48 = (*last->mat >> 16) & 0x1F;
                    hid = (last->type == 1 || last->type == 2) ? last->owner->id & 0x3FF : -1;
                    if (hid >= 0 && hid < gLevelGameObjCount)
                        target->h42 = hid;
                    else
                        target->h42 = -1;
                } else {
                    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
                    target->v7c.x = dir.x;
                    target->v7c.y = dir.y;
                    target->v7c.z = dir.z;
                    target->v5c.x = from.x + dir.x;
                    target->v5c.y = from.y + dir.y;
                    target->v5c.z = from.z + dir.z;
                    target->h42 = -1;
                    /* Retail reads address 8 on PS1 when there is no last hit. */
                    target->h48 = *(int32_t *)((uintptr_t)last + 8) == -1 ? 26 : 25;
                }
                if (obj && (obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj) &&
                    mLosOverride.flag >= 0 &&
                    (!self->npc || (self->npc->w0c & 0x30) || mLosOverride.flag > 0) && !hit201) {
                    if (!losSortedCount)
                        hit201 = 1;
                    else {
                        int32_t dist;

                        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&from, (int32_t *)&target->v5c,
                                                                &dist);
                        if (!isPlayer &&
                            dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < last->dist * last->dist)
                            hit201 = 1;
                    }
                }
                target->w0.b.b17 = hit201;
                target->h40 = obj ? obj->id : -1;
                target->h44 = (hitWindow && win.type == 2) ? win.p[1] : -1;
                if (obj && (obj == gPlayerInfo[0].obj || obj == gPlayerInfo[1].obj)) {
                    if (!(self->target->w0.w & 0x80000) && hit201 && (self->model->b8 & 0x40) &&
                        self->health->hp > 0 && !isPlayer)
                        NPCSetLOSFirstSeen(self, 1);
                    if (!hit201)
                        hit201 = NPCProcessLos(id, pid, 1);
                    target->w0.b.b20 = hit201;
                } else if (isPlayer) {
                    if (hit201 && target->h42 >= 0) {
                        LcObj *seen = lc_gGobjArray[target->h42];

                        if (seen->state == 2) {
                            if (obj && (obj->npc->w0c & 0x30))
                                npcRequestKneel(obj);
                            if (seen->npc->w0c & 0x30)
                                npcRequestKneelRelease(seen);
                        }
                    }
                    if (obj) {
                        if (!hit201)
                            hit201 = NPCProcessLos(pid, id, 1);
                        obj->target->w0.b.b20 = hit201;
                    }
                }
            }
        }
    } while (!done);
    if (id < 0)
        id = pid;
    /* NPCLosUpdateOtherStuff runs on the scratchpad stack */
    SF_SCRATCHPAD_CALL1(NPCLosUpdateOtherStuff, id);
    if (D_801225D0) {
        SysPlaySong(0, 9, lc_gGobjArray[id], 0);
        D_801225D0 = 0;
    }
    NPCDoShootingSchedule();
    if (D_80122624) {
        D_801225B0 = saveA;
        D_80122604 = saveB;
        D_80122624 = 0;
    }
    D_80121EFC = 0;
}

