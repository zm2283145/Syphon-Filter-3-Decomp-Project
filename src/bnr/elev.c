/* SF3 unit: obj_elev_dispatch | SF3ObjElevDispatch */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_elev_dispatch.c,
 * blob 4281daa65d1b60430f49a95db002f077e1b0a775.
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

void SF3ObjElevDispatch(uint8_t *packet)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define FRAME(obj) (*(int32_t **)(ANIM(obj) + 12))
#define MOTION(obj) (*(uint8_t **)((obj) + 12))
#define HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
    extern void SF3ObjElevUpdatePath(uint8_t *, int32_t, int32_t, int32_t);
    extern void SF3ObjElevActivatePath(uint8_t *, int32_t, int32_t, int32_t);
    extern void SF3ObjElevBeginPath(uint8_t *, int32_t, int32_t, int32_t);
    extern void ELEVATORObjInit(uint8_t *, int32_t);
    extern int32_t PathObjectIsAtClosestPoint(uint8_t *, uint8_t *, int16_t, int16_t, uint8_t);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void UseObject(int32_t, uint8_t *);
    extern void UseLockedStringMsg(int32_t, int32_t, int32_t);
    register uint8_t *msg __asm__("$17") = packet;
    register uint8_t *obj __asm__("$16");
    register int32_t id __asm__("$18");
    register int32_t kind __asm__("$19");
    register int32_t slot __asm__("$20");
    register uint32_t message __asm__("$4");
    register SfAddress *objects __asm__("$5");
    register SfAddress *objectSlot __asm__("$4");
    register uint8_t *record __asm__("$2");
    register int32_t startMessage __asm__("$3");
    register uint8_t *activeObject __asm__("$4");
    register int32_t activeKind __asm__("$5");
    volatile int32_t point[4];
    volatile int32_t otherPoint[4];

    __asm__ ("" : "=r"(msg) : "0"(msg));
    id = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(id), "=r"(objects) : "0"(id), "1"(objects));
    {
        register uint8_t *info __asm__("$3") = gameObjectsInfo;
        register int32_t objectOffset __asm__("$2");
        __asm__ ("" : "=r"(info) : "0"(info), "r"(id));
        objectOffset = id * 4;
        objectSlot = (SfAddress *)((uintptr_t)objectOffset + (uintptr_t)objects);
        __asm__ ("" : "=r"(objectOffset), "=r"(objectSlot) : "0"(objectOffset), "1"(objectSlot));
        objectOffset = ((objectOffset + id) * 4 - id) * 4;
        record = (uint8_t *)((uintptr_t)objectOffset + (uintptr_t)info);
    }
    __asm__ ("" : "=r"(record) : "0"(record));
    startMessage = 9;
    __asm__ ("" : "=r"(startMessage) : "0"(startMessage));
    obj = (uint8_t *)(uintptr_t)*objectSlot;
    kind = record[0x2a];
    message = *(volatile uint16_t *)msg;
    slot = *(int16_t *)(record + 0x4a);
    __asm__ ("" : "=r"(obj), "=r"(kind), "=r"(message), "=r"(slot)
                : "0"(obj), "1"(kind), "2"(message), "3"(slot));

    if (message == startMessage) {
        int32_t sender;
        if (!MOTION(obj) || !(obj[0] & 8))
            return;
        sender = *(int32_t *)(msg + 4);
        if (HEALTH((uint8_t *)(uintptr_t)objects[sender]) > 0)
            SF3ObjElevUpdatePath(obj, kind, slot, sender);
    } else if (message == 5) {
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
    } else if (message == 4) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (message == 24) {
        register uint32_t flags __asm__("$3");
        register uint32_t nextTick __asm__("$2") = gExeTick;
        register uint32_t running __asm__("$2");
        uint8_t *actor;
        int32_t *frame;
        int32_t y, actorY;
        register int32_t depth __asm__("$2");
        register uint32_t busy __asm__("$3");
        flags = obj[0];
        __asm__ ("" : "=r"(nextTick), "=r"(flags) : "0"(nextTick), "1"(flags));
        nextTick++;
        __asm__ ("" : "=r"(nextTick) : "0"(nextTick));
        *(uint32_t *)(obj + 4) = nextTick;
        running = flags & 8;
        __asm__ ("" : "=r"(running) : "0"(running) : "memory");
        if (!running)
            return;
        busy = flags & 0x80;
        actor = (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)];
        __asm__ ("" : "=r"(actor) : "0"(actor));
        if (busy)
            return;
        frame = FRAME(obj);
        point[0] = frame[5];
        y = frame[6];
        point[1] = y;
        depth = frame[7];
        __asm__ ("" : "=r"(depth) : "0"(depth));
        y = -y;
        point[1] = y;
        point[2] = depth;
        frame = FRAME(actor);
        otherPoint[0] = frame[5];
        actorY = frame[6];
        otherPoint[1] = actorY;
        {
            register int32_t actorDepth __asm__("$3") = frame[7];
            __asm__ ("" : "=r"(actorDepth) : "0"(actorDepth));
            actorY = -actorY;
            otherPoint[1] = actorY;
            *(int32_t *)&otherPoint[2] = actorDepth;
        }
        if (actorY < y) {
            uint8_t *motion = MOTION(obj);
            *(uint32_t *)(obj + 4) = 0;
            obj[0] |= 0x80;
            if (!*(uint32_t *)(motion + 0x12c)) {
                *(uint32_t *)(motion + 0x124) = 0;
                *(uint32_t *)(motion + 0x12c) = 1;
            } else {
                *(uint32_t *)(motion + 0x124) = 1;
                *(uint32_t *)(motion + 0x12c) = 0;
            }
        }
    } else if (message == 16) {
        obj[0] &= ~0x20;
        if ((uint8_t)PathObjectIsAtClosestPoint(obj, (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 12)],
                                              0, 1, 1)) {
            UseAddUseString(*(int32_t *)(msg + 12), obj, 39);
            SysPostMessage(33, 3, id, *(uint32_t *)(msg + 12), 0, 0, 0, 0);
        }
    } else if (message == 17) {
        if (!(obj[0] & 0x20)) {
            SysPostMessage(23, 4, id, *(uint32_t *)(msg + 12), 0, 0, 0, 0);
            UseRemoveUseString(*(int32_t *)(msg + 12), id);
        }
    } else if (message == 33) {
        uint32_t flags = obj[0];
        if (!(flags & 0x10)) {
            register uint32_t reached __asm__("$2");
            if (flags & 8)
                return;
            obj[0] = flags | 0x20;
            UseObject(*(int32_t *)(msg + 4), obj);
            reached = *(uint32_t *)(obj + 4) >= gExeTick;
            __asm__ ("" : "=r"(reached) : "0"(reached));
            if (reached) {
                SF3ObjElevActivatePath(obj, kind, slot, *(int32_t *)(msg + 4));
            } else {
                activeObject = obj;
                __asm__ ("" : "=r"(activeObject) : "0"(activeObject));
                activeKind = kind;
                goto activate;
            }
        } else {
            UseLockedStringMsg(*(int32_t *)(msg + 4), id, kind);
        }
    } else if (message == 18) {
        if (!(obj[0] & 8) &&
            !(uint8_t)PathObjectIsAtClosestPoint(obj, (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)],
                                               0, 1, 0)) {
            register uint32_t flags __asm__("$2");
            activeObject = obj;
            __asm__ ("" : "=r"(activeObject) : "0"(activeObject));
            flags = activeObject[0];
            __asm__ ("" : "=r"(flags) : "0"(flags));
            activeKind = kind;
            __asm__ ("" : "=r"(activeKind) : "0"(activeKind));
            activeObject[0] = flags | 0x20;
activate:
            SF3ObjElevBeginPath(activeObject, activeKind, slot, *(int32_t *)(msg + 4));
        }
    } else if (message == 23) {
        obj[0] &= ~8;
    } else if (message == 47) {
        uint32_t flags = obj[0];
        if (!(flags & 0x10))
            obj[0] = flags | 0x10;
    } else if (message == 25) {
        uint32_t flags = obj[0];
        if (flags & 0x10)
            obj[0] = flags & ~0x10;
    } else if (message == 39) {
        register int32_t *frame __asm__("$4") = FRAME(obj);
        register int32_t y __asm__("$3");
        register int32_t depth __asm__("$2");
        __asm__ ("" : "=r"(frame) : "0"(frame));
        point[0] = frame[5];
        y = frame[6];
        __asm__ ("" : "=r"(y) : "0"(y));
        point[1] = y;
        depth = frame[7];
        __asm__ ("" : "=r"(depth) : "0"(depth));
        y = -y;
        point[1] = y;
        point[2] = depth;
        **(int32_t **)(msg + 12) = y;
        **(uint16_t **)(msg + 16) = obj[0] | (*(uint32_t *)(MOTION(obj) + 0x124) << 8);
    } else if (message == 40) {
        int32_t *frame = FRAME(obj);
        int32_t y;
        register int32_t depth __asm__("$3");
        otherPoint[0] = frame[5];
        y = frame[6];
        otherPoint[1] = y;
        depth = frame[7];
        __asm__ ("" : "=r"(depth) : "0"(depth));
        otherPoint[1] = -y;
        otherPoint[2] = depth;
        otherPoint[1] = **(int32_t **)(msg + 12);
        EGSFrameSetPosition(*(SfFrame **)(ANIM(obj) + 12), 0, (uint32_t *)otherPoint);
        obj[0] = **(uint8_t **)(msg + 16);
        *(uint32_t *)(MOTION(obj) + 0x124) = (*(uint8_t **)(msg + 16))[1];
        *(uint32_t *)(MOTION(obj) + 0x12c) = *(uint32_t *)(MOTION(obj) + 0x124) != 0;
        if (obj[0] & 8)
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    } else if (message == 2) {
        ELEVATORObjInit(obj, kind);
    }
#undef HEALTH
#undef MOTION
#undef FRAME
#undef ANIM
}

/* SF3 unit: obj_elev_update_path | SF3ObjElevUpdatePath */
#include <stdint.h>

typedef union {
    uint32_t flagsWord;
    struct {
        uint8_t flags, counter;
        int16_t id;
        uint32_t tick;
        uint8_t *animation;
    } state;
} Elevator;

extern int32_t PathHandleEx(Elevator *, int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void SF3ObjElevClearFlagTwo(Elevator *, int32_t);
extern void SF3ObjElevSetFlagTwo(Elevator *, int32_t);
extern void SF3ObjElevChangeSong(Elevator *, int32_t, int32_t);
extern uint32_t gExeTick;
extern uint8_t pathContext[];

void SF3ObjElevUpdatePath(Elevator *lift, int32_t event, int32_t argument, int32_t actor)
{
    uint8_t arrived;
    if (!(lift->state.flags & 8))
        return;
    PathHandleEx(lift, (int32_t)(uintptr_t)pathContext, 1, 0, -1, -1, &arrived);
    if (!arrived) {
        int32_t ready;
        SysPostMessage(9, 4, actor, lift->state.id, 0, 0, 0, 0);
        ready = lift->state.tick >= gExeTick;
        if (!ready) {
            if (lift->state.flags & 2)
                SF3ObjElevClearFlagTwo(lift, actor);
        } else if (!(lift->flagsWord & 0x82)) {
            SF3ObjElevSetFlagTwo(lift, actor);
        }
        return;
    }

    SF3ObjElevClearFlagTwo(lift, actor);
    lift->state.animation[0xa] &= 0xbf;
    lift->state.flags &= 0x77;
    SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)lift->state.id | 0x150000, 0, 0, 0);
    SF3ObjElevChangeSong(lift, event, argument);
}

/* SF3 unit: obj_elev_post | SF3ObjElevClearFlagTwo SF3ObjElevSetFlagTwo */
#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t pad01;
    int16_t id;
} ElevatorObject;

extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjElevClearFlagTwo(ElevatorObject *object, int32_t recipient)
{
    SysPostMessage(36, 5, object->id, recipient, 0, 0, 0, 0);
    object->flags &= (uint8_t)~2;
}

void SF3ObjElevSetFlagTwo(ElevatorObject *object, int32_t recipient)
{
    SysPostMessage(35, 5, object->id, recipient, 0, 0, 0, 0);
    object->flags |= 2;
}

/* SF3 unit: obj_elev_activate_path | SF3ObjElevActivatePath */
#include <stdint.h>

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
    uint8_t reserved2;
    int32_t *frame;
} ElevatorAnim;

typedef struct {
    uint8_t flags;
    uint8_t reserved[7];
    ElevatorAnim *animation;
} Elevator;

extern void SF3ObjElevSetFlagTwo(Elevator *, int32_t);
extern void SF3ObjElevBeginPath(Elevator *, int32_t, int32_t, int32_t);

void SF3ObjElevActivatePath(Elevator *lift, int32_t event, int32_t argument, int32_t actor)
{
    Elevator *object = lift;
    Elevator *incomingObject = lift;
    int32_t recipient;
    int32_t incomingActor = actor;
    int32_t savedEvent = event;
    int32_t savedArgument = argument;
    ElevatorAnim *anim;
    uint8_t flags;
    Elevator *forwardObject;
    int32_t forwardEvent;
    int32_t forwardArgument;
    int32_t forwardActor;

    recipient = incomingActor;
    SF3ObjElevSetFlagTwo(incomingObject, recipient);
    forwardObject = object;
    forwardEvent = savedEvent;
    anim = object->animation;
    forwardArgument = savedArgument;
    flags = anim->flags;
    forwardActor = recipient;
    anim->flags = flags | 0x40;
    SF3ObjElevBeginPath(forwardObject, forwardEvent, forwardArgument, forwardActor);
}

/* SF3 unit: obj_elev_begin_path | SF3ObjElevBeginPath */
#include <stdint.h>

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
    uint8_t reserved2;
    int32_t *frame;
} ElevatorAnim;

typedef struct {
    uint8_t flags;
    uint8_t reserved[7];
    ElevatorAnim *animation;
} Elevator;

extern void SF3ObjElevStartSongs(int32_t, int32_t, int32_t);
extern void SF3ObjElevUpdatePath(Elevator *, int32_t, int32_t, int32_t);

void SF3ObjElevBeginPath(Elevator *lift, int32_t event, int32_t argument, int32_t actor)
{
    struct {
        volatile int32_t x, y;
        int32_t z, pad;
    } position;
    Elevator *object = lift;
    Elevator *incomingObject = lift;
    int32_t savedEvent = event;
    int32_t incomingEvent = event;
    int32_t savedArgument = argument;
    int32_t incomingArgument = argument;
    int32_t incomingActor = actor;
    int32_t savedActor;
    ElevatorAnim *anim;
    int32_t *frame;
    int32_t height;
    int32_t depth;
    Elevator *forwardObject;
    int32_t forwardEvent;
    int32_t forwardArgument;
    int32_t forwardActor;

    anim = object->animation;
    savedActor = incomingActor;
    frame = anim->frame;
    position.x = frame[5];
    height = frame[6];
    position.y = height;
    depth = frame[7];
    position.y = -height;
    position.z = depth;
    SF3ObjElevStartSongs((int32_t)(uintptr_t)incomingObject, incomingEvent, incomingArgument);
    forwardObject = object;
    forwardEvent = savedEvent;
    forwardArgument = savedArgument;
    forwardActor = savedActor;
    forwardObject->flags |= 8;
    SF3ObjElevUpdatePath(forwardObject, forwardEvent, forwardArgument, forwardActor);
}

/* SF3 unit: obj_elev_start_songs | SF3ObjElevStartSongs */
#include <stdint.h>

extern int16_t ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjElevStartSongs(int32_t source, int32_t a, int32_t b)
{
    ObjectPlaySong(a, b, 0, 0, -1, source, 0);
    ObjectPlaySong(a, b, 1, 0, 41, source, 0);
}

/* SF3 unit: obj_elev_song | SF3ObjElevChangeSong */
#include <stdint.h>

extern void ObjectStopSong(int32_t, int32_t, int32_t, int32_t, int32_t);
extern int16_t ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjElevChangeSong(int32_t source, int32_t a, int32_t b)
{
    ObjectStopSong(a, b, 1, 0, 41);
    ObjectPlaySong(a, b, 2, 0, 42, source, 0);
}

