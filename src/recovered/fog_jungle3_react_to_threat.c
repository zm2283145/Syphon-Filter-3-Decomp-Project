#include <stdint.h>

typedef struct { int32_t x, y, z, pad; } JungleVec;
typedef struct { int16_t x, y, z, pad; int32_t opaque; } JunglePoint;
typedef struct {
    JungleVec *from, *to;
    uint8_t *actor, *target;
    JungleVec *rayDirection;
    int32_t opaque, range, *hitFraction;
    JungleVec *hitPosition, *hitNormal;
    int32_t flags, options, mode;
} JungleTrace;

extern uint8_t junglePhaseTimer, jungleSavedPoint, jungleSavedMode, jungleSavedFlag, jungleRestorePath;
extern int32_t jungleThreat[], jungleFirstObject[], junglePlayerMode[];
extern JungleVec jungleSavedMovement[];
extern JunglePoint jungleTemporaryPath[];
extern JunglePoint *jungleSavedPath[];
extern uint8_t *junglePlayer[], *junglePlayer2[], **jungleObjects[], *jungleObjectInfo[];
extern uint8_t jungleHookOne[], jungleHookTwo[], jungleHookThree[];

extern int32_t LevelGetPathInfo(int32_t, int32_t *, JunglePoint **);
extern void npcChangePathData(int32_t, JunglePoint *);
extern void npcSetupHooks(int32_t, void *, void *, void *);
extern void GTEMath_VectorNormal(JungleVec *, JungleVec *);
extern int32_t _LOSPointAlongDirection(JungleTrace *);
extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(JungleVec *, const JungleVec *, int32_t *);
extern void npcMovementGobjSetPathEndPoints(uint8_t *, int32_t, int32_t, int32_t);
extern int32_t EGSMathFIXMul(int32_t, int32_t);
extern void NPCShortScream(int32_t, int32_t);
extern void CASRequestAction(int32_t, int32_t);
extern uint8_t *npcFindGrenade(uint8_t *);

#define READ32(pointer, offset) (*(int32_t *)((pointer) + (offset)))
#define READ16(pointer, offset) (*(int16_t *)((pointer) + (offset)))
#define READPTR(pointer, offset) (*(uint8_t **)((pointer) + (offset)))
#define RELOADPTR(pointer, offset) (*(uint8_t *volatile *)((pointer) + (offset)))
#define VECTOR(pointer, offset) (*(JungleVec *)((pointer) + (offset)))

static __inline__ void planarDifference(JungleVec *delta, const JungleVec *from, const JungleVec *to)
{
    delta->x = from->x - to->x;
    delta->y = 0;
    delta->z = from->z - to->z;
}

void SF3FOG_Jungle3ReactToThreat(uint8_t *actor, const JungleVec *threat, int32_t considerPlayer)
{
    struct {
        JungleVec position, end, direction, threatPosition;
        int32_t pathMode;
        JunglePoint *path;
        JungleVec hit, normal;
        union {
            JungleTrace trace;
            JungleVec impulse;
        } scratch;
        int32_t unused, fraction, distance, playerDistance;
    } frame;
    int32_t adjusted, type, zLimit, zClearance;
    uint8_t *object, *model, *playerState, *item;
    JungleVec *actorPosition;

#define position frame.position
#define end frame.end
#define direction frame.direction
#define threatPosition frame.threatPosition
#define pathMode frame.pathMode
#define path frame.path
#define hit frame.hit
#define normal frame.normal
#define scratch frame.scratch
#define fraction frame.fraction
#define distance frame.distance
#define playerDistance frame.playerDistance

    if (READPTR(actor, 28)[19] == 0 || junglePhaseTimer != 0)
        return;
    actorPosition = (JungleVec *)READPTR(actor, 12);
    junglePhaseTimer = 10;
    position = *actorPosition;
    LevelGetPathInfo(READ16(actor, 2), &pathMode, &path);
    adjusted = 0;
    position.y = path[0].y;
    if (path != jungleTemporaryPath) {
        int32_t z;
        uint16_t y;
        uint32_t flags;
        uint8_t mode, *flagControl, *moveControl, *moveView, *modeControl;
        jungleTemporaryPath[0].x = position.x;
        z = position.z;
        y = path[READPTR(actor, 28)[18]].y;
        jungleSavedPath[0] = path;
        jungleTemporaryPath[0].z = z;
        jungleTemporaryPath[0].y = y;
        /* Retail reloads the NPC state link for each saved field view. */
        object = RELOADPTR(actor, 28);
        flagControl = RELOADPTR(actor, 28);
        moveControl = RELOADPTR(actor, 28);
        jungleSavedPoint = object[18];
        flags = READ32(flagControl, 0);
        modeControl = RELOADPTR(actor, 28);
        moveView = READPTR(moveControl, 8);
        mode = READPTR(modeControl, 8)[60];
        jungleSavedFlag = (flags >> 9) & 1;
        jungleSavedMode = mode;
        jungleSavedMovement[0] = VECTOR(moveView, 16);
        npcChangePathData(READ16(actor, 2), jungleTemporaryPath);
        npcSetupHooks(READ16(actor, 2), jungleHookOne, jungleHookTwo, jungleHookThree);
        jungleRestorePath = 0;
    }

    planarDifference(&direction, &position, threat);
    GTEMath_VectorNormal(&direction, &direction);
    direction.y = 0;
    scratch.trace.from = &position;
    scratch.trace.actor = actor;
    scratch.trace.target = 0;
    scratch.trace.rayDirection = &direction;
    scratch.trace.range = 6400;
    scratch.trace.hitFraction = &fraction;
    scratch.trace.hitPosition = &hit;
    scratch.trace.hitNormal = &normal;
    scratch.trace.flags = 0;
    scratch.trace.options = 0;
    scratch.trace.mode = 0;
    end.x = position.x + (direction.x >> 4);
    end.y = position.y;
    end.z = position.z + (direction.z >> 4);
    position.y += 64;
    _LOSPointAlongDirection(&scratch.trace);

    object = jungleObjects[0][jungleThreat[0]];
    model = READPTR(READPTR(object, 8), 12);
    threatPosition.x = READ32(model, 20);
    threatPosition.y = READ32(model, 24);
    threatPosition.z = READ32(model, 28);
    threatPosition.y = -threatPosition.y;
    position.y -= 64;
    EGSGeometry_GetFuzzyDistancePoint2Point(&position, &hit, &distance);
    if (distance <= 352) {
        adjusted = 1;
        end.x = hit.x + ((normal.x * 96) >> 12);
        end.z = hit.z + ((normal.z * 96) >> 12);
    }
    if (!adjusted && considerPlayer) {
        playerState = READPTR(junglePlayer[0], 20);
        EGSGeometry_GetFuzzyDistancePoint2Point(&position, &VECTOR(playerState, 92), &playerDistance);
        if (playerDistance <= 352) {
            end.x = READ32(playerState, 92) + ((READ32(playerState, 124) * 96) >> 12);
            end.z = READ32(playerState, 100) + ((READ32(playerState, 132) * 96) >> 12);
        }
    }
    if ((jungleObjects[0][jungleThreat[0]][39] & 2) && end.z < threatPosition.z + 96)
        end.z = threatPosition.z + 96;

    READ32(READPTR(READPTR(actor, 28), 8), 16) = 0;
    READ32(READPTR(READPTR(actor, 28), 8), 20) = 0;
    READ32(READPTR(READPTR(actor, 28), 8), 24) = 0;
    GTEMath_VectorNormal(&VECTOR(READPTR(READPTR(actor, 28), 8), 16),
                         &VECTOR(READPTR(READPTR(actor, 28), 8), 16));
    jungleTemporaryPath[1].x = end.x;
    jungleTemporaryPath[1].y = jungleTemporaryPath[0].y;
    jungleTemporaryPath[1].z = end.z;
    READPTR(actor, 28)[18] = 1;
    READPTR(READPTR(actor, 28), 8)[60] = 1;
    npcMovementGobjSetPathEndPoints(actor, 0, 1, 0);

    direction.x = -direction.x;
    direction.y = -direction.y;
    direction.z = -direction.z;
    scratch.impulse.x = EGSMathFIXMul(direction.x, -98304);
    scratch.impulse.y = EGSMathFIXMul(direction.y, -98304);
    scratch.impulse.z = EGSMathFIXMul(direction.z, -98304);
    scratch.impulse.y += 68800;
    if (junglePlayerMode[0] == 16) {
        scratch.impulse.x >>= 1;
        scratch.impulse.y >>= 1;
        scratch.impulse.z >>= 1;
    }
    READ32(READPTR(actor, 12), 96) = 0;
    READ32(READPTR(actor, 12), 100) = 0;
    READ32(READPTR(actor, 12), 104) = 0;
    position = VECTOR(READPTR(actor, 12), 0);
    zLimit = (int32_t)((uint32_t)position.z + 192);
    zClearance = (int32_t)((uint32_t)threatPosition.z - (uint32_t)zLimit);
    if (zClearance > 0) {
        READPTR(actor, 12)[258] = 0;
        npcSetupHooks(jungleFirstObject[0], jungleHookOne, 0, 0);
        READPTR(actor, 28)[19] = 0;
        READ32(READPTR(actor, 28), 0) = (READ32(READPTR(actor, 28), 0) | 0x20000) & ~0x800000;
        NPCShortScream(READ16(actor, 2), 2);
    }
    READ32(READPTR(actor, 12), 112) += scratch.impulse.x;
    READ32(READPTR(actor, 12), 116) += scratch.impulse.y;
    READ32(READPTR(actor, 12), 120) += scratch.impulse.z;
    CASRequestAction(READ16(actor, 2), 147);

    if (actor == junglePlayer[0] || actor == junglePlayer2[0])
        type = READ32(READPTR(actor, 32), 228);
    else
        type = (uint16_t)READ16(jungleObjectInfo[0] + READ16(actor, 2) * 76, 36) & 63;
    if (type != 31)
        return;
    item = npcFindGrenade(actor);
    if ((uint16_t)READ16(item, 0) == 0xff00) {
        item[0] = 1;
        READ32(READPTR(actor, 28), 4) |= 0x2000;
    }

#undef position
#undef end
#undef direction
#undef threatPosition
#undef pathMode
#undef path
#undef hit
#undef normal
#undef scratch
#undef fraction
#undef distance
#undef playerDistance
}
