/* Adapted from SF2 src/recovered/bnr_obj_veh_dispatch.c, OBJ_VEH_0000.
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
typedef uint32_t SfAddress;
extern uint8_t *gameObjectsInfo;
extern SfAddress *gGobjArray;
extern uint8_t gCameraArray[];
extern int16_t sf_level_index_8012E2C4;
extern void EGSDisplayAddAnim(void *, void *);
extern void EGSDisplayDeleteAnim(void *, void *);
extern void CobjAddCollisionBoxGobj(void *, int, int, int, int);
extern void CobjRemoveCollisionBoxGobj(void *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void SF3ObjVehDispatch132(uint8_t *);
extern void *ParticleFindGroup(int16_t);
extern void ParticleFireMove(int16_t, int32_t *);

void SF3ObjVehDispatch(uint8_t *msg)
{
#define PTR(p, off) (*(uint8_t **)((p) + (off)))
#define ID (*(int16_t *)(obj + 2))
#define HP (*(int16_t *)(PTR(obj, 24) + 8))
#define MASK (*(uint32_t *)(obj + 4))
#define COLLISION ((obj[1] & 128) || !(*(uint16_t *)(gameObjectsInfo + ID * 76 + 74) & 2))
#define POST(type, priority) SysPostMessage(type, priority, ID, ID, 0, 0, 0, 0)
    extern void SF3ObjVehUpdatePath(uint8_t *, int32_t, uint32_t, uint8_t *, uint8_t *);
    extern void SF3ObjVehFinishMovement(uint8_t *, int32_t, uint8_t *, uint32_t, int32_t);
    struct VehicleSpawnObject;
    extern void SF3ObjVehSpawnLinkedFire(const struct VehicleSpawnObject *);
    extern void SF3ObjVehStartLinkedFire(uint8_t *, int32_t);
    extern void SF3ObjVehHideParticleFire(uint8_t *);
    extern void SF3ObjVehStopLinkedFire(uint8_t *, int32_t);
    extern void SF3ObjVehDestroyContact(uint8_t *, uint8_t *);
    extern uint8_t SF3ObjVehModeAllowed(uint8_t *, int32_t);
    extern void SF3ObjVehClearPartDamage(uint8_t *, void *);
    extern void SF3ObjVehMarkPart(uint8_t *, void *);
    extern void SF3ObjVehStopLoop(uint8_t *);
    /* Both retail calls pass the kind in a1. The +0xCD8 helper ignores it. */
    extern void SF3ObjVehUpdateHealthTier(uint8_t *, int32_t);
    extern void SF3ObjVehCrash(uint8_t *, int32_t, int32_t);
    extern void SF3ObjVehHideAndQueue(uint8_t *, uint32_t);
    extern void VEHICLEObjInit(uint8_t *, int32_t, uint32_t);
    extern void ObjectSoundBlockLoopStart(int32_t *, int32_t, int32_t, uint8_t *);
    extern void ObjectSoundBlockLoopStop(int32_t *, uint8_t *);
    extern void ObjectRadarAdd(int16_t);
    extern void ObjectRadarRemove(int16_t);
    extern int32_t ObjectVehiclePartsCheck(uint8_t *, int32_t);
    extern void ObjectForceAnimDisplayState(uint8_t *, int32_t);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, void *, uint8_t (*)(uint8_t *, int), void (*)(uint8_t *, void *));
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    extern void ObjectStartAmbientSoundCheck(int32_t, int32_t, int32_t, uint8_t *, int32_t);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void ObjectSavePosition(uint8_t *, uint8_t *);
    extern uint8_t ObjectRestorePositionNPathInfo(uint8_t *, uint8_t *);
    extern int32_t PathGetNumPoints(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern int32_t mVehicleSndData[];
    SfAddress *objects = gGobjArray;
    uint8_t *obj = (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 8)];
#ifdef SF_PS1_MATCHING
    register uint8_t *info __asm__("$2") = (uint8_t *)(ID * 76 + (uintptr_t)gameObjectsInfo);
#else
    uint8_t *info = ID * 76 + gameObjectsInfo;
#endif
    int32_t kind = info[42];
    int32_t flags = *(int16_t *)(info + 74);
    int32_t type = *(uint16_t *)msg;
    int32_t next;

    /* Kind 132 has its own level-specific animation and update events. */
    if (kind == 132) {
        SF3ObjVehDispatch132(msg);
    } else if (type == 9) {
        uint8_t reached, done;
        if (HP <= 0 || !PTR(obj, 12) || !(obj[0] & 8))
            return;
        done = reached = 0;
        SF3ObjVehUpdatePath(obj, kind, flags, &reached, &done);
        if (!reached) {
            POST(9, 4);
        } else {
            SysPostMessage(1, 2, 0xffff, 0xffff, 0x150000 | (uint16_t)ID, 0, 0, 0);
            POST(23, 5);
            if (!done) {
                obj[0] |= 8;
                POST(15, 4);
            }
        }
        if (sf_level_index_8012E2C4 == 10 && kind == 96) {
            /* Track fire one sixteenth of the way along the local Y axis. */
            typedef struct { int32_t x, y, z, pad; } Vec;
            Vec pos, direction;
            int16_t *frame;
            if (!ParticleFindGroup(ID) && HP < (*(int16_t *)(PTR(obj, 24) + 6) >> 1))
                SF3ObjVehSpawnLinkedFire((const struct VehicleSpawnObject *)obj);
            pos = *(Vec *)PTR(obj, 12);
            frame = (int16_t *)PTR(PTR(obj, 8), 12);
            direction.x = frame[2];
            direction.y = frame[5];
            direction.z = frame[8];
            pos.x += direction.x >> 4;
            direction.y = -direction.y;
            pos.y += direction.y >> 4;
            pos.z += direction.z >> 4;
            ParticleFireMove(ID, &pos.x);
        }
    } else if (type == 15) {
        uint8_t reached, done;
        if (!PTR(obj, 12) || !(obj[0] & 8))
            return;
        {
            int32_t health = HP;
            done = 0;
            if (health > 0) {
                reached = 0;
                SF3ObjVehUpdatePath(obj, kind, flags, &reached, &done);
            } else {
                SF3ObjVehFinishMovement(obj, flags, &done, 256, 4096);
            }
        }
        if (!done) {
            next = 15;
            goto post;
        }
        obj[0] &= ~8;
    } else if (type == 5) {
        obj[0] |= 64;
        if (HP > 0) {
            if (obj[0] & 8)
                ObjectSoundBlockLoopStart(mVehicleSndData, 0, -1, obj);
            if (MASK & 0xf00)
                SF3ObjVehSpawnLinkedFire((const struct VehicleSpawnObject *)obj);
            if ((obj[39] & 32) && (obj[0] & 8))
                ObjectRadarAdd(ID);
        } else if (!(obj[0] & 8)) {
            SF3ObjVehStartLinkedFire(obj, flags);
        }
        ObjectHierarchialPartsProcessing(obj, (void *)1, (uint8_t (*)(uint8_t *, int))ObjectVehiclePartsCheck,
                                         (void (*)(uint8_t *, void *))ObjectForceAnimDisplayState);
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        if (COLLISION) {
            if (sf_level_index_8012E2C4 == 17)
                CobjAddCollisionBoxGobj(obj, 1, 0, 0, 1);
            else
                CobjAddCollisionBoxGobj(obj, 1, 0, 1, 1);
        }
    } else if (type == 17) {
        EGSDisplayDeleteAnim(gCameraArray, PTR(obj, 8));
    } else if (type == 4) {
        obj[0] &= ~64;
        if (HP > 0) {
            if (obj[0] & 8)
                ObjectSoundBlockLoopStop(mVehicleSndData, obj);
            if (MASK & 0xf00)
                SF3ObjVehHideParticleFire(obj);
            if (obj[39] & 32)
                ObjectRadarRemove(ID);
        } else if (!(obj[0] & 8)) {
            SF3ObjVehStopLinkedFire(obj, flags);
        }
        ObjectHierarchialPartsProcessing(obj, 0, (uint8_t (*)(uint8_t *, int))ObjectVehiclePartsCheck,
                                         (void (*)(uint8_t *, void *))ObjectForceAnimDisplayState);
        CobjRemoveBulletCollisionBoxGobj(obj);
        if (COLLISION)
            CobjRemoveCollisionBoxGobj(obj);
    } else if (type == 24) {
        if (obj[0] & 8)
            SF3ObjVehDestroyContact(obj, (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)]);
    } else if (type == 16) {
        if (!*(uint32_t *)PTR(obj, 8))
            EGSDisplayAddAnim(gCameraArray, PTR(obj, 8));
        if (HP <= 0 || (*(uint32_t *)obj & 0x8008) != 0x8000)
            return;
        if ((obj[0] & 32) && !(flags & 4))
            return;
        obj[0] = (obj[0] & 127) | 0x28;
        if (flags & 4)
            ObjectVehicleAnimDisplayState(obj, 1);
        else
            ObjectStartAmbientSoundCheck(kind, flags, 0, obj, 0);
        if (obj[0] & 64) {
            if (obj[39] & 32)
                ObjectRadarAdd(ID);
            ObjectSoundBlockLoopStart(mVehicleSndData, 0, -1, obj);
        }
        ObjectRemoveAndIgnoreBulletHoles(obj);
        ObjectHierarchialPartsProcessing(obj, 0, SF3ObjVehModeAllowed, SF3ObjVehClearPartDamage);
        next = 9;
post:
        POST(next, 4);
    } else if (type == 23) {
        if (obj[0] & 8) {
            obj[0] &= ~8;
            if (obj[0] & 64)
                ObjectSoundBlockLoopStop(mVehicleSndData, obj);
            if (!(flags & 4))
                SF3ObjVehStopLoop(obj);
            obj[36] |= 128;
            ObjectHierarchialPartsProcessing(obj, 0, (uint8_t (*)(uint8_t *, int))ObjectVehiclePartsCheck,
                                             SF3ObjVehMarkPart);
        }
        if ((obj[39] & 32) && !(flags & 4)) {
            obj[39] &= ~32;
            ObjectRadarRemove(ID);
        }
    } else if (type == 12) {
        if (HP > 0)
            SF3ObjVehUpdateHealthTier(obj, kind);
        else {
            POST(23, 5);
            SF3ObjVehCrash(obj, kind, *(int32_t *)(msg + 4));
        }
    } else if (type == 39) {
        if (!(obj[1] & 128))
            *(int16_t *)PTR(msg, 16) = HP;
        else
            ObjectSavePosition(obj, msg);
    } else if (type == 40) {
        if (!(obj[1] & 128))
            HP = *(int16_t *)PTR(msg, 16);
        else if (ObjectRestorePositionNPathInfo(obj, msg)) {
            obj[0] |= 32;
            if (flags & 4)
                ObjectVehicleAnimDisplayState(obj, 1);
        } else {
            PathSetPositionToPoint(obj, (obj[0] & 32) ? PathGetNumPoints(obj) - 1 : 0);
            if (obj[0] & 32)
                SF3ObjVehHideAndQueue(obj, flags);
        }
        if (HP > 0) {
            SF3ObjVehUpdateHealthTier(obj, kind);
            if ((*(uint32_t *)obj & 0x8008) == 0x8008) {
                obj[36] &= 127;
                POST(9, 4);
            }
        } else if (PTR(obj, 8)[10] & 8) {
            EGSAnimShowDetailDef(PTR(obj, 8));
        }
    } else if (type == 2) {
        VEHICLEObjInit(obj, kind, flags);
        obj[0] &= ~16;
        MASK &= ~0xf000;
    }
#undef POST
#undef COLLISION
#undef MASK
#undef HP
#undef ID
#undef PTR
}
