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
