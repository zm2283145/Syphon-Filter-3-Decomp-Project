/* SF3 unit: fog_jungle3_first_hook | SF3FOG_Jungle3FirstHook */
#ifdef SF_PS1_MATCHING
#define jungle3BossDamageTimer                   junglePhaseTimer
#define jungle3BossSavePointIndex                jungleSavedPoint
#define jungle3BossSavePrevPointIndex            jungleSavedMode
#define jungle3BossSavePickNewPointFlag          jungleSavedFlag
#define jungle3BossPathReachedFlag               jungleRestorePath
#define jungle3BossSavePathDelta                 jungleSavedMovement
#define jungle3BossPath                          jungleTemporaryPath
#define jungle3BossSavePath                      jungleSavedPath
#endif
#include <stdint.h>
#include "jungle_hooks.inc"

typedef struct { int32_t xyz[4]; } JungleVector;
typedef struct { uint8_t bytes[4]; } JungleBytes;
typedef struct {
    JungleVector position;
    uint8_t reserved[48];
    JungleVector nextPosition;
} JunglePosition;
typedef struct {
    uint8_t reserved[16];
    JungleVector movement;
    uint8_t pad[28], mode;
} JungleMotion;
typedef struct {
    uint32_t flags, unknown;
    JungleMotion *motion;
    uint8_t reserved[6], point, phase, pad[2], delay;
} JungleControl;
typedef struct { uint8_t reserved[8]; int16_t suspended; } JungleState;
typedef struct {
    uint8_t reserved[2];
    int16_t id;
    uint8_t pad[8];
    JunglePosition *position;
    uint32_t unknown;
    void *timer;
    JungleState *state;
    JungleControl *control;
} JungleActor;
typedef struct { uint8_t reserved[36]; uint16_t flags; uint8_t pad[38]; } JungleObjectInfo;

extern JungleVector jungleInitialRecord[], jungle3BossSavePathDelta[];
extern JungleBytes jungleInitialBytes[];
extern JungleObjectInfo *jungleObjectInfo[];
extern uint8_t jungle3BossDamageTimer, jungle3BossSavePointIndex, jungle3BossSavePrevPointIndex, jungle3BossPathReachedFlag[], jungle3BossSavePickNewPointFlag[];
extern void *jungle3BossSavePath[];
extern uint8_t jungle3BossPath[];

extern void SysPostMessage(uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t, uint32_t, uint32_t);
extern void ResetProbTimers(void *);
extern int32_t LevelGetPathInfo(int32_t, int32_t *, void **);
extern void npcChangePathData(int32_t, void *);
extern void npcMovementGobjSetPathEndPoints(JungleActor *, int32_t, int32_t, int32_t);

void jungle3BossAction(JungleActor *actor)
{
    /* Retail copies both records before testing the actor's phase. */
    JungleVector initial = jungleInitialRecord[0];
    JungleBytes initialBytes = jungleInitialBytes[0];
    JungleVector position;
    int32_t pathMode;
    void *path;
    JungleObjectInfo *info;
    JungleControl *control = actor->control;

    if (control->phase == 0) {
        uint8_t ticks = jungle3BossDamageTimer;
        if (ticks >= 6) {
            jungle3BossDamageTimer = ticks - 1;
            return;
        }
        position = actor->position->position;
        position.xyz[2] -= 96;
        actor->position->nextPosition = position;
        if (--jungle3BossDamageTimer != 0)
            return;
        info = jungleObjectInfo[0];
        info[actor->id].flags &= 0xffc0;
        info[actor->id].flags &= 0xbfff;
        actor->state->suspended = -1;
        SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)actor->id | 0xd0000, 0, 0, 0);
        return;
    }

    if (actor->state->suspended == -1)
        return;
    control->delay = 255;
    if (jungle3BossDamageTimer != 0) {
        if (--jungle3BossDamageTimer == 0)
            actor->control->flags |= 0x800000;
        ResetProbTimers(actor->timer);
        actor->control->flags &= ~0x200u;
        return;
    }
    LevelGetPathInfo(actor->id, &pathMode, &path);
    if (path == jungle3BossPath && jungle3BossPathReachedFlag[0] != 0) {
        JungleControl *restored;
        actor->control->point = jungle3BossSavePointIndex;
        actor->control->motion->mode = jungle3BossSavePrevPointIndex;
        restored = actor->control;
        restored->flags = (restored->flags & ~0x200u) | ((jungle3BossSavePickNewPointFlag[0] & 1u) << 9);
        actor->control->motion->movement = jungle3BossSavePathDelta[0];
        npcChangePathData(actor->id, jungle3BossSavePath[0]);
        npcMovementGobjSetPathEndPoints(actor, jungle3BossSavePointIndex, jungle3BossSavePrevPointIndex, 0);
        actor->control->delay = 20;
        actor->control->flags &= 0xc77cffffu;
        return;
    }
    actor->control->flags |= 0x800000;
}

/* SF3 unit: fog_jungle3_set_flag_if_zero | SF3FOG_Jungle3SetFlagIfZero */
#ifdef SF_PS1_MATCHING
#define jungle3BossPathReachedFlag sf3_fog_jungle3_flag
#endif
#include "sf3/recovered.h"
#include "jungle_hooks.inc"

extern uint8_t jungle3BossPathReachedFlag;

/* Point zero requests restoration. The path update waits for the timer. */
void jungle3BossPathPoint(const uint8_t *input)
{
    const uint8_t *referenced = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(input + 28);

    if (referenced[18] == 0)
        jungle3BossPathReachedFlag = 1;
}

/* SF3 unit: fog_jungle3_react_to_threat | SF3FOG_Jungle3ReactToThreat */
#ifdef SF_PS1_MATCHING
#define jungle3BossDamageTimer                   junglePhaseTimer
#define jungle3BossSavePointIndex                jungleSavedPoint
#define jungle3BossSavePrevPointIndex            jungleSavedMode
#define jungle3BossSavePickNewPointFlag          jungleSavedFlag
#define jungle3BossPathReachedFlag               jungleRestorePath
#define mJungle3BayDoorID                        jungleThreat
#define jungle3BossID                            jungleFirstObject
#define jungle3BossSavePathDelta                 jungleSavedMovement
#define jungle3BossPath                          jungleTemporaryPath
#define jungle3BossSavePath                      jungleSavedPath
#endif
#include "sf3/mission_names.h"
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

extern uint8_t jungle3BossDamageTimer, jungle3BossSavePointIndex, jungle3BossSavePrevPointIndex, jungle3BossSavePickNewPointFlag, jungle3BossPathReachedFlag;
extern int32_t mJungle3BayDoorID[], jungle3BossID[], junglePlayerMode[];
extern JungleVec jungle3BossSavePathDelta[];
extern JunglePoint jungle3BossPath[];
extern JunglePoint *jungle3BossSavePath[];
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

void jungle3BossToss(uint8_t *actor, const JungleVec *threat, int32_t considerPlayer)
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

    if (READPTR(actor, 28)[19] == 0 || jungle3BossDamageTimer != 0)
        return;
    actorPosition = (JungleVec *)READPTR(actor, 12);
    jungle3BossDamageTimer = 10;
    position = *actorPosition;
    LevelGetPathInfo(READ16(actor, 2), &pathMode, &path);
    adjusted = 0;
    position.y = path[0].y;
    if (path != jungle3BossPath) {
        int32_t z;
        uint16_t y;
        uint32_t flags;
        uint8_t mode, *flagControl, *moveControl, *moveView, *modeControl;
        jungle3BossPath[0].x = position.x;
        z = position.z;
        y = path[READPTR(actor, 28)[18]].y;
        jungle3BossSavePath[0] = path;
        jungle3BossPath[0].z = z;
        jungle3BossPath[0].y = y;
        /* Retail reloads the NPC state link for each saved field view. */
        object = RELOADPTR(actor, 28);
        flagControl = RELOADPTR(actor, 28);
        moveControl = RELOADPTR(actor, 28);
        jungle3BossSavePointIndex = object[18];
        flags = READ32(flagControl, 0);
        modeControl = RELOADPTR(actor, 28);
        moveView = READPTR(moveControl, 8);
        mode = READPTR(modeControl, 8)[60];
        jungle3BossSavePickNewPointFlag = (flags >> 9) & 1;
        jungle3BossSavePrevPointIndex = mode;
        jungle3BossSavePathDelta[0] = VECTOR(moveView, 16);
        npcChangePathData(READ16(actor, 2), jungle3BossPath);
        npcSetupHooks(READ16(actor, 2), jungleHookOne, jungleHookTwo, jungleHookThree);
        jungle3BossPathReachedFlag = 0;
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

    object = jungleObjects[0][mJungle3BayDoorID[0]];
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
    if ((jungleObjects[0][mJungle3BayDoorID[0]][39] & 2) && end.z < threatPosition.z + 96)
        end.z = threatPosition.z + 96;

    READ32(READPTR(READPTR(actor, 28), 8), 16) = 0;
    READ32(READPTR(READPTR(actor, 28), 8), 20) = 0;
    READ32(READPTR(READPTR(actor, 28), 8), 24) = 0;
    GTEMath_VectorNormal(&VECTOR(READPTR(READPTR(actor, 28), 8), 16),
                         &VECTOR(READPTR(READPTR(actor, 28), 8), 16));
    jungle3BossPath[1].x = end.x;
    jungle3BossPath[1].y = jungle3BossPath[0].y;
    jungle3BossPath[1].z = end.z;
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
        npcSetupHooks(jungle3BossID[0], jungleHookOne, 0, 0);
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

/* SF3 unit: fog_jungle3_destroyed | SF3FOG_Jungle3Destroyed */
#include "sf3/mission_names.h"
#include "sf3/recovered.h"
#include "jungle_hooks.inc"

extern const JungleObjectRecord *jungleObjectTable;
extern int32_t jungle3BossID;
extern void jungleReactToPosition(uint8_t *actor, const int32_t *position,
                                  uint32_t considerPlayer);

void iJungle3DamageDestroyedCallback(int16_t index)
{
    uint8_t *tracked = (uint8_t *)(uintptr_t)gGobjArray[jungle3BossID];

    if (jungleObjectTable[index].category == 95) {
        const uint8_t *destroyed = (const uint8_t *)(uintptr_t)gGobjArray[index];
        const uint8_t *state = (const uint8_t *)(uintptr_t)*(const SfAddress *)(destroyed + 8);
        const int32_t *coords = (const int32_t *)(uintptr_t)*(const SfAddress *)(state + 12);
        int32_t from[4], to[4];
        int32_t distance;
        register int32_t *from_pos;

        from[0] = coords[5];
        from[1] = coords[6];
        from[2] = coords[7];
        from[1] = (int32_t)(0u - (uint32_t)from[1]);

        state = (const uint8_t *)(uintptr_t)*(const SfAddress *)(tracked + 8);
        coords = (const int32_t *)(uintptr_t)*(const SfAddress *)(state + 12);
        from_pos = from;
        to[0] = coords[5];
        to[1] = coords[6];
        to[2] = coords[7];
        to[1] = (int32_t)(0u - (uint32_t)to[1]);

        EGSGeometry_GetFuzzyDistancePoint2Point(to, from_pos, &distance);
        if (distance < 1280)
            jungleReactToPosition(tracked, from_pos, 0);
    }
}

/* SF3 unit: fog_jungle3_gated_vector_call | SF3FOG_Jungle3GatedVectorCall */
#include "sf3/recovered.h"
#include "jungle_hooks.inc"

extern uint32_t jungleCurrentPlayerMode;
extern SfAddress sf3_joystick_actor_0;
void jungleReactToPosition(uint8_t *actor, const SfOffset4 *position,
                           uint32_t considerPlayer);

void jungle3BossDamage(uint8_t *input)
{
    const uint8_t *state = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(input + 24);

    if (*(const int16_t *)(state + 14) == 18 &&
        jungleCurrentPlayerMode - 16u < 2u) {
        const uint8_t *actor = (const uint8_t *)(uintptr_t)sf3_joystick_actor_0;
        const SfOffset4 *source = (const SfOffset4 *)(uintptr_t)
            *(const SfAddress *)(actor + 12);
        SfOffset4 local = *source;

        jungleReactToPosition(input, &local, 1);
    }
}

/* SF3 unit: fog_jungle3_object_event | SF3FOG_Jungle3ObjectEvent */
#ifdef SF_PS1_MATCHING
#define jungle3BossDamageTimer sf3_fog_jungle3_event_flag
#endif
#include "sf3/mission_names.h"
#include "sf3/recovered.h"
#include "jungle_hooks.inc"

extern const JungleObjectRecord *jungleObjectTable;
extern int32_t jungle3BossID;
extern int32_t mJungle3BayDoorID;
extern uint8_t jungle3BossDamageTimer;
extern uint8_t sf3_fog_jungle3_first_hook[];

void iJungle3FinishInit(const uint8_t *object, int32_t event)
{
    int32_t index;

    if (event == 1) {
        index = *(const int16_t *)(object + 2);
        if (jungleObjectTable[index].subtype == 17) {
            SfAddress first = (SfAddress)(uintptr_t)sf3_fog_jungle3_first_hook;
            SfAddress third = (SfAddress)(uintptr_t)jungle3BossDamage;
            uint8_t *state;

            jungle3BossID = index;
            npcSetupHooks(index, first, 0, third);
            jungle3BossDamageTimer = 0;
            state = (uint8_t *)(uintptr_t)*(const SfAddress *)(object + 24);
            *(int16_t *)(state + 8) = 32767;
            npcCrouchRelease(object);
            return;
        }
    }

    if (event == 35) {
        index = *(const int16_t *)(object + 2);
        if (jungleObjectTable[index].subtype == 16)
            mJungle3BayDoorID = index;
    }
}

/* SF3 unit: fog_jungle3_install | SF3FOG_Jungle3Install */
#include "sf3/mission_names.h"
#include "sf3/recovered.h"

extern SfAddress sf3_fog_object_event_hook;
extern void iJungle3DamageDestroyedCallback(int16_t index);
extern void iJungle3FinishInit(const uint8_t *object, int32_t event);

void Jungle3Init(int32_t mode)
{
    (void)mode;
    sf3_fog_object_event_hook = (SfAddress)(uintptr_t)iJungle3FinishInit;
    DamageSetDestroyedCallback((SfAddress)(uintptr_t)iJungle3DamageDestroyedCallback);
}

