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
