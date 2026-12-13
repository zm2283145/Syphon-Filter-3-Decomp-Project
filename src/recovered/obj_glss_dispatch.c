/* Adapted from SF2 src/recovered/bnr_obj_glss_dispatch.c, OBJ_GLSS_0000.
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
#define DISPATCH_REG(reg) __asm__(reg)
#else
#define DISPATCH_REG(reg)
#endif

void SF3ObjGlssDispatch(uint8_t *packet)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern void SF3ObjGlssShowDetail(uint8_t *, int32_t);
    extern void SF3ObjGlssImpact(uint8_t *, int32_t, int32_t);
    extern void SF3ObjGlssShatter(uint8_t *, int32_t);
    extern void SF3ObjGlssUpdateModel(uint8_t *);
    extern void SF3ObjGlssDestroyLinked(uint8_t *);
    extern void GLASSObjInit(uint8_t *, int32_t);
    extern void CobjAddWindowGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveWindowGobj(uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void DamageExplosion(int32_t, int32_t *, uint8_t);
    extern void DamageGasCloud(int32_t, int32_t *, uint8_t, int32_t);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void ObjectGlassForceShatter(int32_t, uint8_t *, int32_t, int32_t, int32_t);
    extern void ObjectBeamCheckAndDestroy(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    uint8_t *msg = packet;
    uint8_t *obj;
    int32_t kind;
    register uint32_t message DISPATCH_REG("$4");
    int32_t index;
    SfAddress *objects;
    register int32_t id DISPATCH_REG("$3");
    register int32_t firstMessage DISPATCH_REG("$3");

    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    obj = (uint8_t *)(uintptr_t)objects[index];
    id = OBJECT_ID(obj);
#ifdef SF_PS1_MATCHING
    /* Schedule the packet read after the object ID load. */
    __asm__ ("" : "=r"(msg) : "0"(msg), "r"(id));
#endif
    message = *(volatile uint16_t *)msg;
    {
        int32_t offset = id * 19;
        register uint8_t *base DISPATCH_REG("$3");
        uint8_t *record;
        base = gameObjectsInfo;
        offset *= 4;
        record = (uint8_t *)((uint32_t)offset + (uintptr_t)base);
        firstMessage = 5;
        kind = record[42];
    }

    if (message == firstMessage) {
        uint32_t flags = obj[0];
        uint32_t updated;
        uint8_t *anim;
        if (flags & 0x40)
            return;
        updated = flags | 0x40;
        anim = ANIM(obj);
        obj[0] = updated;
        if (!(anim[10] & 8) || obj[38] == 15 || kind == 97) {
            if (kind != 97 || HEALTH(obj) > 0)
                CobjAddWindowGobj(obj, 1, 0, 0);
        } else {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        }
        if (!(obj[0] & 1))
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
    } else if (message == 4) {
        uint32_t flags = obj[0];
        uint32_t updated;
        uint8_t *anim;
        if (!(flags & 0x40))
            return;
        updated = flags & 0xbf;
        anim = ANIM(obj);
        obj[0] = updated;
        if (!(anim[10] & 8) || obj[38] == 15 || kind == 97) {
            if (kind != 97 || HEALTH(obj) > 0)
                CobjRemoveWindowGobj(obj);
        } else {
            CobjRemoveBulletCollisionBoxGobj(obj);
        }
        if (!(obj[0] & 1))
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (message == 24) {
        if (HEALTH(obj) <= 0)
            return;
        if (kind == 44 || obj[38] == 15 || kind == 97)
            SysPostMessage(24, 4, OBJECT_ID(obj), *(uint32_t *)(msg + 4), 0, 0, 0, 0);
        else if (kind == 43) {
            register uint8_t *impactObject DISPATCH_REG("$4") = obj;
            int32_t source = *(int32_t *)(msg + 4);
            SF3ObjGlssImpact(impactObject, 43, source);
        }
    } else if (message == 12) {
        uint32_t flags;
        volatile int32_t position[4];
        register int32_t *point DISPATCH_REG("$18");
        int32_t *frame;
        int32_t height;
        int32_t depth;
        if (HEALTH(obj) > 0)
            goto damageDetail;
        flags = obj[0];
        if (flags & 0x80)
            return;
        obj[0] = flags | 0x80;
        point = (int32_t *)position;
        if (kind == 97)
            goto breakLinked;
        frame = *(int32_t **)(ANIM(obj) + 12);
        position[0] = frame[5];
        height = frame[6];
        position[1] = height;
        depth = frame[7];
        position[1] = -height;
        *(int32_t *)&position[2] = depth;
        if (kind == 39) {
            SysPlaySong(1, 18, 0, point);
            DamageExplosion(*(int32_t *)(msg + 4), point, 0);
        } else if (kind == 40) {
            DamageGasCloud(*(int32_t *)(msg + 4), point, 0, 0);
        } else if (kind == 41) {
            ObjectRemoveAndIgnoreBulletHoles(obj);
            ObjectGlassForceShatter(*(int32_t *)(msg + 4), obj, 6, (int32_t)(uintptr_t)point,
                                    (int32_t)(uintptr_t)point);
        }
        goto breakGlass;
breakLinked:
        SF3ObjGlssShatter(obj, *(int32_t *)(msg + 4));
    } else if (message == 39) {
        **(int16_t **)(msg + 16) = HEALTH(obj);
    } else if (message == 40) {
        uint8_t *anim;
        **(int16_t **)(msg + 16) = HEALTH(obj);
        if (HEALTH(obj) > 0)
            goto damageDetail;
        obj[0] |= 0x80;
        obj[1] |= 0x80;
        if (kind != 97) {
breakGlass:
            SF3ObjGlssShowDetail(obj, kind);
            ObjectBeamCheckAndDestroy(obj);
            SF3ObjGlssDestroyLinked(obj);
            return;
        }
        obj[0] |= 1;
        anim = ANIM(obj);
        if (!(anim[10] & 8))
            obj[39] |= 2;
        else
            EGSAnimShowDetailDef(anim);
    } else {
        goto initialize;
    }
    return;

damageDetail:
    if (kind == 41)
        SF3ObjGlssUpdateModel(obj);
    return;

initialize:
    if (message == 2)
        GLASSObjInit(obj, kind);
#undef OBJECT_ID
#undef HEALTH
#undef ANIM
}
