/* SF3 unit: obj_tgt_dispatch | SF3ObjTgtDispatch */
/* Adapted from SF2 src/recovered/bnr_obj_tgt_dispatch.c, OBJ_TGT_0000.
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

void SF3ObjTgtDispatch(uint8_t *packet)
{
#define RECORD(id) (gameObjectsInfo + (id) * 76)
#define ID(obj) (*(int16_t *)((obj) + 2))
#define HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
    extern int16_t sf_level_index_8012E2C4;
    extern int16_t SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SF3ObjTgtRestoreDisplay(uint8_t *, int32_t);
    extern void SF3ObjTgtShatter(uint8_t *, int32_t);
    extern void SF3ObjTgtCheckFall(uint8_t *, uint8_t *);
    extern void SF3ObjTgtApplyDamage(uint8_t *, int32_t, int32_t);
    extern void SF3ObjTgtAdvancePath(uint8_t *, uint8_t *);
    extern void SF3ObjTgtShowFire(uint8_t *);
    extern void SF3ObjTgtHideFire(uint8_t *);
    extern void TGTObjInit(uint8_t *, int32_t);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectSoundBlockLoopStart(int *, int32_t, int32_t, int16_t *);
    extern void ObjectSoundBlockLoopStop(int *, uint8_t *);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern int32_t mTgtSpecialSndData[];
    uint8_t *msg = packet;
    uint8_t *obj;
    int32_t kind;
    register uint32_t message DISPATCH_REG("$18");
    int32_t index;
    SfAddress *objects;
    register int32_t id DISPATCH_REG("$3");
    uint8_t *record;
    int32_t trigger;

    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    obj = (uint8_t *)(uintptr_t)objects[index];
    id = ID(obj);
#ifdef SF_PS1_MATCHING
    /* Schedule the packet read after the object ID load. */
    __asm__ ("" : "=r"(msg) : "0"(msg), "r"(id));
#endif
    message = *(volatile uint16_t *)msg;
    {
        int32_t offset = id * 19;
        register uint8_t *base DISPATCH_REG("$3");
        base = gameObjectsInfo;
        offset *= 4;
        record = (uint8_t *)((uint32_t)offset + (uintptr_t)base);
    }
    trigger = 9;
    kind = record[0x2a];

    if (message == trigger) {
        /* Preserve the retail space between the completion flag and saved registers. */
        struct { uint8_t done; uint8_t reserved[16]; } local;
        if (!*(uint8_t **)(obj + 12) || !(obj[0] & 8))
            return;
        local.done = 0;
        if (kind == 124)
            SF3ObjTgtCheckFall(obj, &local.done);
        else if (kind == 93)
            SF3ObjTgtAdvancePath(obj, &local.done);
        if (local.done)
            obj[0x24] &= ~0x40;
    } else if (message == 5) {
        uint32_t limitedKind;
        if (sf_level_index_8012E2C4 == 1 && !(obj[0] & 0x80) && kind == 124)
            ObjectSoundBlockLoopStart(mTgtSpecialSndData, 0, 47, (int16_t *)obj);
        if (kind != 93)
            obj[0] |= 0x40;
        if ((obj[0] & 0x80) && kind == 31)
            SF3ObjTgtShowFire(obj);
        if (kind == 93 || (kind == 125 && HEALTH(obj) <= 0))
            return;
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        limitedKind = (uint32_t)(kind - 32);
        if (limitedKind < 2 && *(int16_t *)(RECORD(ID(obj)) + 0x4a))
            return;
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 0);
    } else if (message == 4) {
        uint32_t limitedKind;
        if (sf_level_index_8012E2C4 == 1 && kind == 124)
            ObjectSoundBlockLoopStop(mTgtSpecialSndData, obj);
        if (kind != 93)
            obj[0] &= ~0x40;
        if ((obj[0] & 0x80) && kind == 31)
            SF3ObjTgtHideFire(obj);
        if (kind == 93 || (kind == 125 && HEALTH(obj) <= 0))
            return;
        CobjRemoveBulletCollisionBoxGobj(obj);
        limitedKind = (uint32_t)(kind - 32);
        if (limitedKind < 2 && *(int16_t *)(RECORD(ID(obj)) + 0x4a))
            return;
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
    } else if (message - 16 < 2) {
        int32_t linked;
        if (kind != 93 || HEALTH(obj) <= 0)
            return;
        linked = *(int32_t *)(record + 0x30);
        if (message == 16) {
            obj[0] |= 0x40;
            ObjectSoundBlockLoopStart(mTgtSpecialSndData, 0, -1, (int16_t *)obj);
        } else {
            obj[0] &= ~0x40;
            ObjectSoundBlockLoopStop(mTgtSpecialSndData, obj);
        }
        if (linked != -1)
            SysPostMessage((uint8_t)message, 4, 0xfffe, linked, *(uint32_t *)(msg + 12),
                           *(uint32_t *)(msg + 16), 0, 0);
    } else if (message == 12) {
        uint32_t flags;
        if (HEALTH(obj) > 0)
            return;
        flags = obj[0];
        if (flags & 0x80)
            return;
        flags |= 0x80;
        obj[0] = flags;
        if ((uint32_t)(kind - 123) < 2 || (uint32_t)(kind - 32) < 2) {
            SF3ObjTgtApplyDamage(obj, kind, *(int32_t *)(msg + 4));
            if (sf_level_index_8012E2C4 == 1) {
                ObjectSoundBlockLoopStop(mTgtSpecialSndData, obj);
                SysPlaySong(0, 48, obj, 0);
            }
            return;
        }
        if (kind == 92) {
            goto restore;
        } else if (kind == 21) {
            ObjectElectronicDestruction(obj, *(int32_t *)(msg + 4));
            return;
        } else if (kind == 31) {
            if (flags & 0x40)
                SF3ObjTgtShowFire(obj);
        } else if (kind == 125) {
            SF3ObjTgtShatter(obj, *(int32_t *)(msg + 4));
            return;
        } else if (kind == 93) {
            ObjectSoundBlockLoopStop(mTgtSpecialSndData, obj);
            if (obj[1] & 0x80) {
                obj[0x24] |= 0x40;
                return;
            }
        }
restore:
        SF3ObjTgtRestoreDisplay(obj, *(int32_t *)(msg + 4));
    } else if (message == 40) {
        if (HEALTH(obj) <= 0) {
            uint32_t flags = obj[0] | 0x80;
            uint8_t *anim = ANIM(obj);
            obj[0] = flags;
            if (!(anim[10] & 8)) {
                obj[0x27] |= 2;
                ObjectRemoveAndIgnoreBulletHoles(obj);
            } else {
                EGSAnimShowDetailDef(anim);
            }
        }
    } else if (message == 2) {
        TGTObjInit(obj, kind);
    }
#undef ANIM
#undef HEALTH
#undef ID
#undef RECORD
}

/* SF3 unit: obj_tgt_restore_display | SF3ObjTgtRestoreDisplay */
#include <stdint.h>

typedef struct {
    uint8_t reserved[8];
    uint8_t *detail;
    uint8_t reserved2[27];
    uint8_t flags;
} TargetObject;

extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
extern void EGSAnimShowDetailDef(uint8_t *);
extern void EGSDisplayRemoveDamage(uint8_t *);

void SF3ObjTgtRestoreDisplay(TargetObject *target)
{
    uint8_t *detail = target->detail;

    if (!(detail[10] & 8)) {
        target->flags |= 2;
        ObjectRemoveAndIgnoreBulletHoles((uint8_t *)target);
    } else {
        EGSAnimShowDetailDef(detail);
        EGSDisplayRemoveDamage((uint8_t *)target);
    }
}

/* SF3 unit: obj_tgt_shatter | SF3ObjTgtShatter */
/* Adapted from SF2 src/recovered/bnr_obj_tgt.c, OBJ_TGT_0654.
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
#include <stdint.h>

typedef struct {
    uint8_t state;
    uint8_t reserved[7];
    uint8_t *detail;
    uint8_t reserved2[27];
    uint8_t flags;
} Target;

extern int32_t gExploDir[];
extern void ObjectGetTransformedBoundingBox(Target *, int32_t *);
extern void *ParticleGlassPaneWallShatter(int32_t, Target *, int32_t *, int32_t *, int32_t *);
extern void SysPlaySong(int32_t, int32_t, Target *, int32_t);
extern void CobjRemoveBulletCollisionBoxGobj(Target *);
extern void CobjRemoveCollisionBoxGobj(Target *);
extern void EGSDisplayRemoveDamage(Target *);
extern void EGSAnimShowDetailDef(uint8_t *);

void SF3ObjTgtShatter(Target *target, int32_t shooter)
{
    int32_t bounds[8];

    if (target->state & 0x40) {
        ObjectGetTransformedBoundingBox(target, bounds);
        ParticleGlassPaneWallShatter(shooter, target, bounds, bounds + 4, gExploDir);
        SysPlaySong(0, 45, target, 0);
        CobjRemoveBulletCollisionBoxGobj(target);
        CobjRemoveCollisionBoxGobj(target);
    }

    if (!(target->detail[10] & 8)) {
        target->flags |= 2;
    } else {
        EGSDisplayRemoveDamage(target);
        EGSAnimShowDetailDef(target->detail);
    }
}

/* SF3 unit: obj_tgt_check_fall | SF3ObjTgtCheckFall */
#include <stdint.h>

typedef struct {
    int32_t x, y, z, pad;
} Vec;

typedef struct {
    uint8_t reserved[12];
    int32_t *frame;
} TargetAnim;

typedef struct {
    uint8_t reserved[32];
    Vec position;
} TargetMotion;

typedef struct {
    uint8_t flags;
    uint8_t reserved1;
    uint16_t id;
    uint8_t reserved2[4];
    TargetAnim *anim;
    TargetMotion *motion;
    uint8_t reserved3[23];
    uint8_t controls;
} TargetObject;

extern uint32_t gExeTick;
extern int32_t gExploDir[];
extern uint8_t *ParticleExplosion(int32_t, int32_t *, int32_t, int32_t, int32_t);
extern int MovementRemoveGobj(TargetObject *);

void SF3ObjTgtCheckFall(TargetObject *object, uint8_t *settled)
{
    TargetObject *target = object;
    Vec position;
    volatile Vec small;
    volatile Vec large;
    TargetAnim *anim;
    int32_t *frame;
    int32_t *effectPosition;
    int32_t owner;
    int32_t direction;
    int32_t height;
    int32_t depth;
    uint32_t tick = gExeTick;
    uint32_t id;

    id = target->id;
    if ((tick & 3) == (id & 3)) {
        anim = target->anim;
        owner = -1;
        frame = anim->frame;
        effectPosition = (int32_t *)&small;
        direction = (int32_t)(uintptr_t)gExploDir;
        small.x = frame[5];
        height = frame[6];
        small.y = height;
        depth = frame[7];
        small.y = -height;
        small.z = depth;
        ParticleExplosion(owner, effectPosition, direction, 2048, 0);
    }
    position = target->motion->position;
    owner = -1;
    if (position.y <= 0) {
        uint8_t flags;
        uint8_t controls;

        anim = target->anim;
        frame = anim->frame;
        effectPosition = (int32_t *)&large;
        direction = (int32_t)(uintptr_t)gExploDir;
        large.x = frame[5];
        height = frame[6];
        large.y = height;
        depth = frame[7];
        large.y = -height;
        large.z = depth;
        ParticleExplosion(owner, effectPosition, direction, 4096, 0);
        MovementRemoveGobj(target);
        controls = target->controls;
        flags = target->flags;
        target->controls = controls | 2;
        target->flags = flags & ~8;
        *settled = 1;
    }
}

/* SF3 unit: obj_tgt_apply_damage | SF3ObjTgtApplyDamage */
/*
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
#include <stdint.h>

typedef uint32_t SfAddress;
extern uint8_t *gameObjectsInfo;
extern SfAddress *gGobjArray;

void SF3ObjTgtApplyDamage(uint8_t *target, int32_t reason, int32_t source)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define MOTION(obj) (*(uint8_t * volatile *)((obj) + 12))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern void damageAtPosition(int32_t, int32_t *, uint32_t) __asm__("DamageExplosion");
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void MovementAddGobj(uint8_t *);
    extern int32_t rand(void);
    extern void DamageGOBJDestroy(uint8_t *, uint8_t *, int16_t);
    extern void ObjectHugeExplosion(uint8_t *, int32_t);
    register uint8_t *obj __asm__("$18") = target;
    register int32_t mode __asm__("$16") = reason;
    register int32_t origin __asm__("$17");
    register int32_t fullMode __asm__("$19");
    volatile int32_t pos[4];
    volatile int32_t delta[4];
    register uint8_t *initialAnim __asm__("$2");
    register int32_t *frame __asm__("$3");
    register int32_t *position __asm__("$5");
    register int32_t owner __asm__("$4");
    register int32_t width __asm__("$2");
    register int32_t height __asm__("$2");
    register int32_t depth __asm__("$3");
    register uint32_t damageType __asm__("$6");

    __asm__ ("" : "=r"(obj), "=r"(mode) : "0"(obj), "1"(mode));
    initialAnim = ANIM(obj);
    __asm__ ("" : "=r"(initialAnim) : "0"(initialAnim));
    origin = source;
    frame = *(int32_t **)(initialAnim + 12);
    __asm__ ("" : "=r"(frame) : "0"(frame), "r"(origin));
    owner = origin;
    __asm__ ("" : "=r"(owner) : "0"(owner));
    width = frame[5];
    __asm__ ("" : "=r"(width) : "0"(width));
    position = (int32_t *)pos;
    __asm__ ("" : "=r"(position) : "0"(position));
    pos[0] = width;
    height = frame[6];
    __asm__ ("" : "=r"(height) : "0"(height));
    damageType = 0;
    __asm__ ("" : "=r"(damageType) : "0"(damageType));
    pos[1] = height;
    depth = frame[7];
    __asm__ ("" : "=r"(depth) : "0"(depth));
    pos[1] = -height;
    *(int32_t *)&pos[2] = depth;
    damageAtPosition(owner, position, damageType);

    fullMode = mode;
    __asm__ ("" : "=r"(fullMode) : "0"(fullMode));
    mode = (int16_t)mode;
    __asm__ ("" : "=r"(mode) : "0"(mode), "r"(fullMode));
    if (mode == 123) {
        uint8_t *anim = ANIM(obj);
        if (!(anim[10] & 8)) {
            obj[0x27] |= 2;
            ObjectRemoveAndIgnoreBulletHoles(obj);
        } else {
            EGSAnimShowDetailDef(anim);
            EGSDisplayRemoveDamage(obj);
        }
    } else if (mode == 124) {
        obj[0] |= 8;
        MovementAddGobj(obj);
        delta[2] = 0;
        *(int32_t *)&delta[0] = 0;
        delta[1] = (rand() % 10 * 327 + 3276) * 32;
        *(int32_t *)(MOTION(obj) + 0x70) += delta[0];
        *(int32_t *)(MOTION(obj) + 0x74) += delta[1];
        *(int32_t *)(MOTION(obj) + 0x78) += delta[2];
        {
            int32_t turn = rand() % 15 * 4096;
            delta[1] = 0;
            *(int32_t *)&delta[0] = (turn / 360) * 4096;
        }
        delta[2] = ((rand() % 15 * 4096) / 360) * 4096;
        *(int32_t *)(MOTION(obj) + 0xf0) += delta[0];
        *(int32_t *)(MOTION(obj) + 0xf4) += delta[1];
        *(int32_t *)(MOTION(obj) + 0xf8) += delta[2];
        ObjectRemoveAndIgnoreBulletHoles(obj);
        obj[0x24] |= 0x40;
    } else {
        int32_t reference;
        if (*(int16_t *)(gameObjectsInfo + 76 * OBJECT_ID(obj) + 0x4a)) {
            uint8_t *anim = ANIM(obj);
            if (!(anim[10] & 8)) {
                obj[0x27] |= 2;
                ObjectRemoveAndIgnoreBulletHoles(obj);
            } else {
                EGSAnimShowDetailDef(anim);
                EGSDisplayRemoveDamage(obj);
            }
        }
        reference = *(int32_t *)(gameObjectsInfo + 76 * OBJECT_ID(obj) + 0x30);
        if (reference != -1) {
            SfAddress *objects = gGobjArray;
            uint8_t *linked = (uint8_t *)(uintptr_t)objects[reference];
            uint8_t *attacker;
            *(int16_t *)(*(uint8_t **)(linked + 24) + 8) = 1;
            attacker = origin == -1 ? 0 : (uint8_t *)(uintptr_t)objects[origin];
            DamageGOBJDestroy(linked, attacker, 16);
        }
        {
            register int32_t explosionMode __asm__("$2") = (int16_t)fullMode;
            __asm__ ("" : "=r"(explosionMode) : "0"(explosionMode));
            if (explosionMode == 33)
                ObjectHugeExplosion(obj, origin);
        }
    }
#undef OBJECT_ID
#undef MOTION
#undef ANIM
}

/* SF3 unit: obj_tgt_advance_path | SF3ObjTgtAdvancePath */
#include <stdint.h>

typedef struct {
    uint8_t reserved[12];
    int32_t *frame;
} TargetAnim;

typedef struct {
    uint8_t flags;
    uint8_t reserved1;
    uint16_t id;
    uint8_t reserved2[4];
    TargetAnim *anim;
    uint8_t reserved3[27];
    uint8_t controls;
} TargetObject;

extern uint32_t gExeTick;
extern int32_t gExploDir[];
extern uint8_t pathContext[];
extern void ParticleExplosion(int32_t, int32_t *, int32_t *, int32_t, int32_t);
extern int32_t PathHandleEx(TargetObject *, int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *);

void SF3ObjTgtAdvancePath(TargetObject *target, uint8_t *settled)
{
    volatile int32_t position[4];
    TargetAnim *anim;
    int32_t *frame;
    int32_t *effectPosition;
    int32_t owner;
    int32_t *direction;
    int32_t height;
    int32_t depth;
    uint32_t tick = gExeTick;
    uint32_t id = target->id;

    if ((tick & 3) == (id & 3)) {
        anim = target->anim;
        owner = -1;
        frame = anim->frame;
        effectPosition = (int32_t *)position;
        direction = gExploDir;
        position[0] = frame[5];
        height = frame[6];
        position[1] = height;
        depth = frame[7];
        position[1] = -height;
        position[2] = depth;
        ParticleExplosion(owner, effectPosition, direction, 2048, 0);
    }
    PathHandleEx(target, (int32_t)(uintptr_t)pathContext, 4, 0, -1, -1, settled);
    if (*settled) {
        uint8_t flags = target->flags;
        uint8_t controls = target->controls;
        target->flags = flags & ~8;
        target->controls = controls | 2;
    }
}

/* SF3 unit: obj_tgt_fire | SF3ObjTgtShowFire */
#include <stdint.h>

typedef struct {
    uint8_t reserved[20];
    int32_t position[3];
} TargetTransform;

typedef struct {
    uint8_t reserved[12];
    TargetTransform *transform;
} TargetDetail;

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t object_id;
    uint8_t reserved2[4];
    TargetDetail *detail;
} TargetObject;

extern void ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);

void SF3ObjTgtShowFire(TargetObject *object)
{
    int32_t position[3];

    if (!(object->flags & 2)) {
        TargetTransform *transform;
        object->flags |= 2;
        transform = object->detail->transform;
        position[0] = transform->position[0];
        position[1] = transform->position[1];
        position[2] = transform->position[2];
        position[1] = -position[1];
        ParticleFireShow(object->object_id, position, 1024, 0);
    }
}

/* SF3 unit: obj_tgt_hide_fire | SF3ObjTgtHideFire */
#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t object_id;
} TargetObject;

extern int32_t mWaterSndData[];
extern void ParticleFireHide(int16_t);
extern void ObjectSoundBlockLoopStop(int32_t *, uint8_t *);

void SF3ObjTgtHideFire(TargetObject *object)
{
    if (object->flags & 2) {
        object->flags &= (uint8_t)~2;
        ParticleFireHide(object->object_id);
        ObjectSoundBlockLoopStop(mWaterSndData, (uint8_t *)object);
    }
}

