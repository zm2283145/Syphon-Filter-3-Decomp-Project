/* SF3 unit: fog_africa2_clear_state | SF3FOG_Africa2ClearState */
#include "sf3/mission_names.h"
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define mCaveinRocks sf3_fog_africa2_word_a
#define mCaveinRocksDoneFalling sf3_fog_africa2_word_b
#define mCaveinShakePosFound sf3_fog_africa2_byte
#endif
extern int32_t mCaveinRocks;
extern int32_t mCaveinRocksDoneFalling;
extern uint8_t mCaveinShakePosFound;

void AFRICA2Init(int32_t mode)
{
    (void)mode;
    mCaveinRocks = 0;
    mCaveinRocksDoneFalling = 0;
    mCaveinShakePosFound = 0;
}

/* SF3 unit: fog_africa2_boulder_dispatch | SF3FOG_Africa2BoulderDispatch */
#ifdef SF_PS1_MATCHING
#define mCaveinRocks                             africaTriggerCount
#define mCaveinRocksDoneFalling                  africaSmokeActive
#define mCaveinShakePosFound                     fixedShakeOrigin
#define mCaveinShakePos                          shakeOrigin
#define mCaveinShakeInfo                         sf3_fog_africa2_shake
#define mCaveinShakeVector2                      shakeParameters
#endif
#include "sf3/mission_names.h"
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_colo_schedule_dispatch.c,
 * blob b043933f2a5bbbfa51e39d74cd150fcc3377561b.
 *
 * MIT License
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"
extern uint32_t gExeTick;

#ifdef SF_PS1_MATCHING
#define BOULDER_REGISTER(reg) __asm__(reg)
#define BOULDER_KEEP(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BOULDER_KEEP_ORDER(v) __asm__ volatile ("" : "=r"(v) : "0"(v))
#define BOULDER_KEEP_PAIR(x, y) __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define BOULDER_KEEP_PAIR_ORDER(x, y) __asm__ volatile ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define BOULDER_KEEP_STORE(v) __asm__ volatile ("" : : "m"(v))
#else
#define BOULDER_REGISTER(reg)
#define BOULDER_KEEP(v) ((void)0)
#define BOULDER_KEEP_ORDER(v) ((void)0)
#define BOULDER_KEEP_PAIR(x, y) ((void)0)
#define BOULDER_KEEP_PAIR_ORDER(x, y) ((void)0)
#define BOULDER_KEEP_STORE(v) ((void)0)
#endif


/* The AFRICA2 world assigns BOULD, BOULDB and BOULDC to dispatch class 112. */
void FALLINGObjDispatch(uint8_t *message)
{
#define I16(p, n) (*(int16_t *)((p) + (n)))
#define U16(p, n) (*(uint16_t *)((p) + (n)))
#define U32(p, n) (*(uint32_t *)((p) + (n)))
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
    typedef struct {
        int32_t coord[4];
    } BoulderPoint;
    extern void PathGetPoint(uint8_t *, int32_t, BoulderPoint *);
    extern void MovementAddGobj(uint8_t *);
    extern void MovementRemoveGobj(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void ParticleSmoke(int32_t, int32_t *, const void *, int32_t, int32_t);
    extern void iCaveinStopCallback(const uint8_t *);
    extern void iCaveinStartCallback(uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void DamageGOBJDestroy(uint8_t *, uint8_t *, int32_t);
    extern void GameCameraShakeStart(uint8_t *, uint8_t *, int32_t, int32_t, uint8_t *, int32_t, BoulderPoint *);
    extern int32_t PathGetVelocity(uint8_t *);
    extern void SysExeTickQueueTimer(void (*)(uint8_t *), int32_t, uint8_t *);
    extern int32_t PathGetNumPoints(uint8_t *);
    extern void LevelCreateGOBJ(int32_t, SfAddress);
    extern uint8_t PathSetupEX(void *, uint8_t);
    extern void MovementGobjInit(uint8_t *, int32_t, BoulderPoint *, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern uint8_t *primaryPlayer, *firstCamera, *secondCamera;
    extern uint8_t isMultiplayer, mCaveinShakePosFound;
    extern uint32_t mCaveinRocksDoneFalling, mCaveinRocks;
    extern uint8_t sf3_fog_africa2_smoke_direction[], mCaveinShakeInfo[], mCaveinShakeVector2[];
    extern BoulderPoint mCaveinShakePos;
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[U32(message, 8)];
    register uint8_t *shake BOULDER_REGISTER("$19");
    uint8_t *params;
    register int32_t stop BOULDER_REGISTER("$16");
    BoulderPoint point, position;
    uint32_t kind = U16(message, 0), flags;
    int32_t index, id;

    if (kind == 9) {
        uint32_t tick;
        uint32_t deadline;
        register uint32_t due BOULDER_REGISTER("$2");
        if (!PTR(object, 12))
            return;
        tick = gExeTick;
        deadline = U32(object, 4);
        due = deadline < tick;
        stop = 0;
        if (due) {
            uint32_t status;
            uint32_t mode;
            status = object[1];
            mode = status & 7;
            if (!mode) {
                object[1] = (status & 0xf8) | 2;
                PathGetPoint(object, 1, &point);
                MovementAddGobj(object);
                I16(PTR(object, 12), 262) = point.coord[1];
            } else if (mode == 2) {
                if ((uint8_t)movementGobjIsStopMoving(object)) {
                    object[1] = (object[1] & 0xf8) | 4;
                    MovementRemoveGobj(object);
                    PathSetPositionToPoint(object, 1);
                    ++mCaveinRocksDoneFalling;
                    stop = 1;
                    if (!(mCaveinRocksDoneFalling & 2)) {
                        SysPlaySong(1, 19, object, 0);
                    } else {
                        uint8_t *graphics;
                        uint8_t *model;
                        int32_t owner;
                        int32_t *coords;
                        const uint8_t *preset;
                        int32_t scale;
                        int32_t x;
                        int32_t y, z;
                        SysPlaySong(1, 20, object, 0);
                        graphics = PTR(object, 8);
                        BOULDER_KEEP_ORDER(graphics);
                        /* The owner ID is independent of the pending graphics pointer load. */
                        owner = -1;
                        BOULDER_KEEP_ORDER(owner);
                        model = PTR(graphics, 12);
                        BOULDER_KEEP_ORDER(model);
                        coords = position.coord;
                        x = U32(model, 20);
                        BOULDER_KEEP_ORDER(x);
                        preset = sf3_fog_africa2_smoke_direction;
                        position.coord[0] = x;
                        y = U32(model, 24);
                        BOULDER_KEEP_ORDER(y);
                        scale = 4096;
                        BOULDER_KEEP_PAIR(y, scale);
                        position.coord[1] = y;
                        z = U32(model, 28);
                        position.coord[1] = (int32_t)(0u - (uint32_t)y);
                        position.coord[2] = z;
                        ParticleSmoke(owner, coords, preset, scale, 0);
                    }
                    if (mCaveinRocks == mCaveinRocksDoneFalling)
                        iCaveinStopCallback(object);
                }
            }
        }
        {
            register uint32_t ended BOULDER_REGISTER("$2") = (uint8_t)stop;
            if (ended)
                return;
            BOULDER_KEEP(ended);
        }
        {
            id = I16(object, 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        }
    } else if (kind == 17) {
        mCaveinRocksDoneFalling = 0;
        mCaveinRocks = 0;
        iCaveinStopCallback(object);
    } else if (kind == 5) {
        CobjAddBulletCollisionBoxGobj(object, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)object, 1, 0, 1, 1);
    } else if (kind == 4) {
        CobjRemoveBulletCollisionBoxGobj(object);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)object);
    } else if (kind == 24) {
        if ((object[1] & 7) == 2) {
            uint8_t *sender;
            sender = (uint8_t *)(uintptr_t)gGobjArray[U32(message, 4)];
            if (I16(PTR(sender, 24), 8) > 0)
                DamageGOBJDestroy(sender, object, 16);
            if (I16(sender, 2) == I16(primaryPlayer, 2))
                sender[39] |= 8;
        }
    } else if (kind == 18 || kind == 16) {
        BoulderPoint *origin;
        int32_t delay;
        int32_t *camera;
        int32_t target;
        int32_t enabled;
        uint8_t *shake_arg;
        uint32_t multiple;
        if (I16(PTR(object, 24), 8) <= 0 || (object[1] & 7))
            return;
        if (!mCaveinShakePosFound)
            mCaveinShakePos = *(BoulderPoint *)PTR(primaryPlayer, 12);
        shake = mCaveinShakeInfo;
        shake_arg = shake;
        BOULDER_KEEP_ORDER(shake_arg);
        target = -1;
        enabled = 1;
        BOULDER_KEEP_PAIR_ORDER(target, enabled);
        params = mCaveinShakeVector2;
        camera = (int32_t *)firstCamera;
        origin = &mCaveinShakePos;
        GameCameraShakeStart((uint8_t *)camera, shake_arg, target, enabled, params, 0, origin);
        multiple = isMultiplayer;
        shake_arg = shake;
        if (multiple) {
            target = -1;
            camera = (int32_t *)secondCamera;
            GameCameraShakeStart((uint8_t *)camera, shake_arg, target, 1, params, 0, origin);
        }
        delay = object[1] & 0x80;
        if (delay)
            delay = PathGetVelocity(object);
        else
            delay = 10;
        SysExeTickQueueTimer(iCaveinStartCallback, delay, object);
    } else if (kind == 39) {
        U32(PTR(message, 12), 0) = object[1];
    } else if (kind == 40) {
        flags = U32(PTR(message, 12), 0);
        object[1] = flags;
        if (I16(PTR(object, 24), 8) > 0) {
            index = 0;
            if ((flags & 7) == 4)
                index = PathGetNumPoints(object) - 1;
            PathGetPoint(object, index, &point);
            EGSFrameSetPosition((SfFrame *)PTR(PTR(object, 8), 12), 0, (const uint32_t *)&point);
        } else {
            object[39] |= 2;
        }
    } else if (kind == 2) {
        object[38] = 0;
        LevelCreateGOBJ(I16(object, 2), 0);
        PathSetupEX(object, 1);
        {
            uint32_t state;
            if (PTR(object, 12))
                state = object[1] | 0x80;
            else
                state = object[1] & 0x7f;
            object[1] = state;
            BOULDER_KEEP_STORE(object[1]);
        }
        {
            uint8_t *actor = object;
            int32_t zero = 0;
            object[38] = 6;
            U32(PTR(object, 8), 24) = 0;
            PTR(object, 8)[9] = 21;
            U32(object, 4) = 0;
            object[1] &= 0xf8;
            PathGetPoint(actor, zero, &position);
        }
        MovementGobjInit(object, 0, &position, 0, 0);
        PhysicsGobjBasicInit(object, 0x1e000, 1);
        CollisionGobjBasicInit(object, PTR(PTR(object, 12), 4), 819, 2048, 2048, 819);
    }
#undef PTR
#undef U32
#undef U16
#undef I16
}

/* SF3 unit: fog_africa2_trigger_chain | SF3FOG_Africa2TriggerChain */
#ifdef SF_PS1_MATCHING
#define mCaveinRocks                             africaTriggerCount
#define mCaveinRocksDoneFalling                  africaSmokeActive
#endif
#include "sf3/mission_names.h"
#include <stdint.h>

typedef struct {
    uint8_t unused;
    uint8_t flags;
    int16_t objectId;
    int32_t eventTick;
} AfricaTrigger;

typedef struct {
    uint8_t prefix[48];
    int32_t nextTrigger;
    uint8_t suffix[24];
} AfricaObjectInfo;

extern int32_t mCaveinRocks, mCaveinRocksDoneFalling, gExeTick;
extern AfricaObjectInfo *africaObjectInfo;
extern AfricaTrigger **africaObjects;
extern int32_t PathGetVelocity(AfricaTrigger *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void iCaveinStartCallback(AfricaTrigger *trigger)
{
    AfricaTrigger *start = trigger;
    int32_t next, tick;

    if (mCaveinRocksDoneFalling)
        return;
    tick = gExeTick;
    trigger->eventTick = tick;
    SysPostMessage(9, 4, trigger->objectId, trigger->objectId, 0, 0, 0, 0);
    mCaveinRocks = 1;
    /* The messages go out immediately. Each boulder reads its own delayed
     * start tick, accumulated from the previous link in the chain. */
    next = africaObjectInfo[trigger->objectId].nextTrigger;
    while (next != -1) {
        int32_t delay;

        trigger = africaObjects[next];
        if (trigger->flags & 128) {
            delay = PathGetVelocity(trigger);
            goto advance_tick;
        }
        delay = 10;
advance_tick:
        tick += delay;
        trigger->eventTick = tick;
        SysPostMessage(9, 4, start->objectId, next, 0, 0, 0, 0);
        next = africaObjectInfo[trigger->objectId].nextTrigger;
        mCaveinRocks++;
    }
}

/* SF3 unit: fog_africa2_smoke | SF3FOG_Africa2Smoke */
#ifdef SF_PS1_MATCHING
#define mCaveinShakeInfo                         sf3_fog_africa2_shake
#endif
#include "sf3/mission_names.h"
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define mCaveinRocksDoneFalling sf3_fog_africa2_word_b
#endif
extern int32_t mCaveinRocksDoneFalling;
extern int32_t sf3_fog_africa2_smoke_direction;
extern struct { uint32_t word; int32_t active; } mCaveinShakeInfo;
extern void ParticleSmoke(int32_t id, const int32_t *position,
                          const int32_t *direction, int32_t scale, int32_t flags);
extern void GameCameraShakeStop(uint8_t *shake);

void iCaveinStopCallback(const uint8_t *object)
{
    const uint8_t *frame = (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    register const int32_t *coords = (const int32_t *)(uintptr_t)*(const SfAddress *)(frame + 12);
    int32_t position[4];

    position[0] = coords[5];
    position[1] = coords[6];
    mCaveinRocksDoneFalling = 0;
    position[2] = coords[7];
    position[1] = (int32_t)(0u - (uint32_t)position[1]);
    ParticleSmoke(-1, position, &sf3_fog_africa2_smoke_direction, 4096, 0);
    GameCameraShakeStop((uint8_t *)&mCaveinShakeInfo);
}

