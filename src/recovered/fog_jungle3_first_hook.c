#include <stdint.h>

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

extern JungleVector jungleInitialRecord[], jungleSavedMovement[];
extern JungleBytes jungleInitialBytes[];
extern JungleObjectInfo *jungleObjectInfo[];
extern uint8_t junglePhaseTimer, jungleSavedPoint, jungleSavedMode, jungleRestorePath[], jungleSavedFlag[];
extern void *jungleSavedPath[];
extern uint8_t jungleTemporaryPath[];

extern void SysPostMessage(uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t, uint32_t, uint32_t);
extern void ResetProbTimers(void *);
extern int32_t LevelGetPathInfo(int32_t, int32_t *, void **);
extern void npcChangePathData(int32_t, void *);
extern void npcMovementGobjSetPathEndPoints(JungleActor *, int32_t, int32_t, int32_t);

void SF3FOG_Jungle3FirstHook(JungleActor *actor)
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
        uint8_t ticks = junglePhaseTimer;
        if (ticks >= 6) {
            junglePhaseTimer = ticks - 1;
            return;
        }
        position = actor->position->position;
        position.xyz[2] -= 96;
        actor->position->nextPosition = position;
        if (--junglePhaseTimer != 0)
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
    if (junglePhaseTimer != 0) {
        if (--junglePhaseTimer == 0)
            actor->control->flags |= 0x800000;
        ResetProbTimers(actor->timer);
        actor->control->flags &= ~0x200u;
        return;
    }
    LevelGetPathInfo(actor->id, &pathMode, &path);
    if (path == jungleTemporaryPath && jungleRestorePath[0] != 0) {
        JungleControl *restored;
        actor->control->point = jungleSavedPoint;
        actor->control->motion->mode = jungleSavedMode;
        restored = actor->control;
        restored->flags = (restored->flags & ~0x200u) | ((jungleSavedFlag[0] & 1u) << 9);
        actor->control->motion->movement = jungleSavedMovement[0];
        npcChangePathData(actor->id, jungleSavedPath[0]);
        npcMovementGobjSetPathEndPoints(actor, jungleSavedPoint, jungleSavedMode, 0);
        actor->control->delay = 20;
        actor->control->flags &= 0xc77cffffu;
        return;
    }
    actor->control->flags |= 0x800000;
}
