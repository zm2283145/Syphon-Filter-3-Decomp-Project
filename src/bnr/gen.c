/* SF3 unit: obj_gen_dispatch | SF3ObjGenDispatch */
#include "sf3/main_names.h"
/* Adapted from SF2 src/recovered/bnr_obj_gen.c, OBJ_GEN_Dispatch.
 *
 * MIT License
 *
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

#ifdef SF_PS1_MATCHING
#define GEN_REGISTER(name) __asm__(name)
#else
#define GEN_REGISTER(name)
#endif

/* The generator module retains SF2's collision and sound behavior. SF3 also
 * links a scripted actor, tracks its target and triggers its shooting state. */
void SF3ObjGenDispatch(uint8_t *message)
{
    extern uint8_t mGenSndData[];
    extern void ObjectSoundBlockLoopStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern void ObjectSoundBlockLoopStop(uint8_t *data, uint8_t *gobj);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void GENObjInit(uint8_t *gobj, int32_t kind);
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern uint8_t *linkedObject;
    extern int32_t linkIndex, steadyTicks;
    extern int16_t D_80122046;
    extern uint8_t ssTankEnabled, ssTankReady;
    extern void EGSDisplayAddAnim(void *, void *);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByRotation(void (*callback)(void), uint8_t *, Vec *, int32_t);
    extern void EGSFrameSetOrientation(void *, void *, Vec *, void *);
    extern void EGSFrameUpdateHierarchy(void *);
    /* The SF2 map names this shooting routine NPCTakeShot. */
    extern void func_80083DA8(uint8_t *, int32_t);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    int32_t type = *(uint16_t *)message;
    int32_t index = *(int16_t *)(gobj + 2);
    int32_t kind = gameObjectsInfo[index * 76 + 42];
    if (type == 5) {
        if (!(gobj[0] & 0x40)) {
            gobj[0] |= 0x40;
            ObjectSoundBlockLoopStart(mGenSndData, 0, -1, gobj);
            if (gobj != linkedObject && !(gobj[0] & 2)) {
                CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
            }
            if (!(gobj[0] & 1)) {
                CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, kind == 42);
            }
        }
    } else if (type == 4) {
        if (gobj[0] & 0x40) {
            gobj[0] &= ~0x40;
            ObjectSoundBlockLoopStop(mGenSndData, gobj);
            if (!(gobj[0] & 2)) {
                CobjRemoveBulletCollisionBoxGobj(gobj);
            }
            if (!(gobj[0] & 1)) {
                CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
            }
        }
    } else if (type == 16) {
        EGSDisplayAddAnim(gCameraArray, *(void **)(gobj + 8));
        gobj[39] |= 1;
    } else if (type == 9) {
        uint8_t *frame, *target;
        Vec point, other, direction, delta, facing, position;
        int32_t distance;
        register Vec *pointPtr GEN_REGISTER("$17");
        register Vec *directionPtr GEN_REGISTER("$18");
        ssTankReady = 0;
        if (!ssTankEnabled)
            return;
        {
            register int start GEN_REGISTER("$4") = 0;
#ifdef SF_PS1_MATCHING
            __asm__("" : "=r"(start) : "0"(start));
#endif
            if (linkIndex < 0) {
                register int count GEN_REGISTER("$5") = gLevelGameObjCount;
                register int hasObjects GEN_REGISTER("$2") = start < count;
                if (hasObjects) {
                    int objectIndex = 0;
                    int activeState = 2;
                    int targetKind = 66;
                    register int limit GEN_REGISTER("$6") = count;
                    uint8_t *info = gameObjectsInfo;
                    SfAddress *objects = gGobjArray;
                    for (;;) {
                        if (((uint8_t *)(uintptr_t)*objects)[38] == activeState &&
                            *(int16_t *)(info + 74) == targetKind)
                            goto found;
                        info += 76;
                        ++objectIndex;
                        ++objects;
                        if (objectIndex >= limit)
                            break;
                    }
                    goto post;
                found:
                    linkIndex = objectIndex;
                    D_80122046 = objectIndex;
                } else {
                    goto post;
                }
            } else if (gobj == linkedObject) {
                CobjRemoveBulletCollisionBoxGobj(gobj);
            }
        }
    post:
        SysPostMessage(9, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
        target = (uint8_t *)(uintptr_t)gGobjArray[linkIndex];
        frame = *(uint8_t **)(target + 8);
        linkedObject = target;
        frame[8] |= 8;
        {
            register int16_t *link GEN_REGISTER("$4") = *(int16_t **)(linkedObject + 20);
            int id;
            if (!link)
                return;
            id = *link;
            if (id == -1)
                return;
            target = (uint8_t *)(uintptr_t)gGobjArray[id];
        }
#define FRAME(o) (*(uint8_t **)(*(uint8_t **)((o) + 8) + 12))
        frame = FRAME(target);
        point.x = *(int32_t *)(frame + 20);
        point.y = *(int32_t *)(frame + 24);
        point.z = *(int32_t *)(frame + 28);
        point.y = -point.y;
        frame = FRAME(gobj);
        facing.x = *(int16_t *)(frame + 4);
        facing.y = *(int16_t *)(frame + 10);
        facing.z = *(int16_t *)(frame + 16);
        facing.y = -facing.y;
        frame = FRAME(gobj);
        /* Preserve the original scheduling of the teleport arguments across
         * the frame loads and the fixed-size vector copy. */
#ifdef SF_PS1_MATCHING
        __asm__ volatile ("" : : : "$4", "$6", "$7");
#endif
        {
            void (*callback)(void);
            int flags;
            Vec *newPosition;
            int y;
            callback = MovementGobjRequestTeleport;
            direction.x = *(int32_t *)(frame + 20);
            newPosition = &position;
            y = *(int32_t *)(frame + 24);
            flags = 0;
            direction.y = y;
            direction.z = *(int32_t *)(frame + 28);
            direction.y = -direction.y;
            position = direction;
            position.y += 64;
            movementExecuteResetFunction_ByRotation(callback, linkedObject, newPosition, flags);
        }
        pointPtr = &point;
        directionPtr = &direction;
        if (!(*(uint32_t *)*(uint8_t **)(linkedObject + 20) & 0x20000))
            return;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(pointPtr), "=r"(directionPtr) : "0"(pointPtr), "1"(directionPtr));
#endif
        EGSGeometry_GetFuzzyDistancePoint2Point(&pointPtr->x, &other.x, &distance);
        point.y -= 128;
        direction.x = point.x - direction.x;
        direction.y = point.y - direction.y;
        direction.z = point.z - direction.z;
        GTEMath_VectorNormal((uint32_t *)directionPtr, (uint32_t *)directionPtr);
        delta.x = direction.x - facing.x;
        delta.y = direction.y - facing.y;
        delta.z = direction.z - facing.z;
        if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 65536) {
            GTEMath_VectorNormal((uint32_t *)&delta, (uint32_t *)&delta);
            steadyTicks = 0;
            delta.x >>= 5;
            delta.y >>= 5;
            delta.z >>= 5;
        } else {
            steadyTicks++;
        }
        facing.x += delta.x;
        facing.y = -150;
        facing.z += delta.z;
        if (steadyTicks > 20)
            ssTankReady = 1;
        EGSFrameSetOrientation(FRAME(gobj), 0, &facing, 0);
        EGSFrameUpdateHierarchy(FRAME(gobj));
#undef FRAME
    } else if (type == 6) {
        if (linkedObject) {
            uint8_t *rec = *(uint8_t **)(linkedObject + 28);
            uint32_t *bits;
            int32_t bit = 8;
            *(uint32_t *)(rec + 4) |= 0x20000000;
            rec = *(uint8_t **)(*(uint8_t **)(linkedObject + 28) + 8);
            *(uint32_t *)(rec + 36) = (*(uint32_t *)(rec + 36) & 0xffe0ffff) | 0x50000;
            (*(uint8_t **)(*(uint8_t **)(linkedObject + 28) + 8))[56] = 0;
            *(int16_t *)(*(uint8_t **)(linkedObject + 20) + 62) = 200;
            bits = *(uint32_t **)(linkedObject + 16);
            if ((uintptr_t)bits & 3) {
                bit += ((uintptr_t)bits & 3) * 8;
                bits = (uint32_t *)((uintptr_t)bits & ~(uintptr_t)3);
            }
            {
                int32_t word = bit >> 5;
                uint32_t mask = 1 << (bit & 31);
                bits[word] |= mask;
            }
            func_80083DA8(linkedObject, 320);
        }
    } else if (type == 24) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) > 0 && kind == 42) {
            SysPostMessage(24, 4, index, *(uint32_t *)(message + 4), 0, 0, 0, 0);
        }
    } else if (type == 2) {
        GENObjInit(gobj, kind);
    }
}
