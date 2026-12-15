/* SF3 unit: obj_veh_dispatch | SF3ObjVehDispatch */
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
    extern void SF3ObjVehSpawnLinkedFire(struct VehicleSpawnObject *);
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
    uint8_t *info = (uint8_t *)(ID * 76 + (uintptr_t)gameObjectsInfo);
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
                SF3ObjVehSpawnLinkedFire((struct VehicleSpawnObject *)obj);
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
                SF3ObjVehSpawnLinkedFire((struct VehicleSpawnObject *)obj);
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

/* SF3 unit: obj_veh_dispatch_132 | SF3ObjVehDispatch132 */
/* OBJ_VEH +0xAA8. The module dispatcher forwards messages for type 132.
 * Only the level-9 variant rotates about Z. Other levels use the X rotation. */
#include <stdint.h>

typedef struct { int32_t x, y, z; } Triple;
typedef struct { Triple xyz; int32_t pad; } Rotation;
typedef struct { uint16_t kind, pad; int32_t from, to; } Message;
extern uint8_t **gGobjArray;
extern uint8_t *gameObjectsInfo;
extern uint8_t gCameraArray[];
extern int16_t sf_level_index_8012E2C4;
extern void EGSDisplayAddAnim(void *, void *);
extern void EGSDisplayDeleteAnim(void *, void *);
extern void EGSFrameRotateYXZ(void *, int32_t, Rotation *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void InitFunction_09648(void *);
/* The retail loader provides the module base in S7. The empty constraints
 * preserve the original three-word vector copies and their separate pad loads. */
#ifdef SF_PS1_MATCHING
register const uint8_t *module __asm__("$23");
#define VEH_REG(reg) __asm__(reg)
#define VEH_ORDER() __asm__ volatile("" : : : "memory")
#define VEH_KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#else
extern const uint8_t *module;
#define VEH_REG(reg)
#define VEH_ORDER() ((void)0)
#define VEH_KEEP(value) ((void)(value))
#endif

void SF3ObjVehDispatch132(uint8_t *raw)
{
    Message *msg = (Message *)raw;
    Rotation normal, special;
    uint8_t *obj, *info;
    int id, kind, addMessage;
    register int subtype VEH_REG("$5");
    int tag;
    const uint8_t *base;
    register Rotation *rot VEH_REG("$8");
    register Rotation *alt VEH_REG("$7");

    VEH_ORDER();
    base = module;
    VEH_KEEP(base);
    base += 0x2D48;
    {
        const Rotation *v = (const Rotation *)base;
        int x = v->xyz.x;
        register int y VEH_REG("$3") = v->xyz.y;
        int z = v->xyz.z;
        normal.xyz.x = x;
        normal.xyz.y = y;
        normal.xyz.z = z;
    }
    VEH_ORDER();
    normal.pad = ((const Rotation *)base)->pad;
    VEH_ORDER();
    base = module;
    VEH_KEEP(base);
    base += 0x2D58;
    {
        const Rotation *v = (const Rotation *)base;
        int x = v->xyz.x;
        register int y VEH_REG("$3") = v->xyz.y;
        int z = v->xyz.z;
        special.xyz.x = x;
        special.xyz.y = y;
        special.xyz.z = z;
    }
    VEH_ORDER();
    special.pad = ((const Rotation *)base)->pad;
    VEH_ORDER();
    rot = &normal;
    VEH_KEEP(rot);

    obj = gGobjArray[msg->to];
    info = *(int16_t *)(obj + 2) * 76 + gameObjectsInfo;
    kind = msg->kind;
#ifdef SF_PS1_MATCHING
    __asm__ volatile("" : : : "$3", "$7");
#endif
    addMessage = 16;
    subtype = info[42];
    tag = *(int16_t *)(info + 74);
#ifdef SF_PS1_MATCHING
    __asm__("" : "=r"(addMessage) : "0"(addMessage), "r"(subtype), "r"(tag), "r"(kind));
#else
    (void)subtype;
#endif
    alt = &special;

    if (kind == addMessage) {
        EGSDisplayAddAnim(gCameraArray, *(void **)(obj + 8));
    } else if (kind == 17) {
        EGSDisplayDeleteAnim(gCameraArray, *(void **)(obj + 8));
    } else if (kind == 9) {
        if (tag == 666) {
            obj[39] &= ~1;
            EGSDisplayDeleteAnim(gCameraArray, *(void **)(obj + 8));
        } else {
            uint8_t *anim = *(uint8_t **)(obj + 8);
            EGSFrameRotateYXZ(*(void **)(anim + 12), 0, sf_level_index_8012E2C4 == 9 ? alt : rot);
            obj[39] |= 1;
            id = *(int16_t *)(obj + 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        }
    } else if (kind == 2) {
        InitFunction_09648(obj);
        id = *(int16_t *)(obj + 2);
        SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    }
}

/* SF3 unit: obj_veh_display_mode | SF3ObjVehSetDisplayMode */
#include <stdint.h>

typedef struct {
    uint8_t pad00[10];
    uint8_t flags;
} VehicleDisplay;

typedef struct {
    uint8_t pad00[4];
    uint32_t flags;
    VehicleDisplay *display;
} VehicleObject;

extern void EGSAnimShowDetailDef(VehicleDisplay *display);

void SF3ObjVehSetDisplayMode(VehicleObject *object, uint32_t mode)
{
    uint32_t flags = object->flags;
    VehicleDisplay *display = object->display;

    object->flags = (flags & ~0xf00u) | ((mode << 8) & 0xf00u);
    if (display->flags & 8)
        EGSAnimShowDetailDef(display);
}

/* SF3 unit: obj_veh_update_health_tier | SF3ObjVehUpdateHealthTier */
#include <stdint.h>

typedef struct {
    uint8_t reserved[6];
    uint16_t maximum;
    int16_t current;
} VehicleHealth;

typedef struct {
    uint32_t reserved;
    uint32_t state;
    uint8_t padding[16];
    const VehicleHealth *health;
} VehicleObject;

struct VehicleSpawnObject;
extern void SF3ObjVehSpawnLinkedFire(struct VehicleSpawnObject *);

void SF3ObjVehUpdateHealthTier(uint8_t *vehicle, int32_t unusedKind)
{
    VehicleObject *object = (VehicleObject *)vehicle;
    const VehicleHealth *health;
    uint32_t maxBits;
    int32_t maximum, oneThird, twoThirds, tier;
    int32_t current;
    uint32_t state;

    health = object->health;
    maxBits = (uint32_t)health->maximum << 16;
    maximum = (int32_t)maxBits >> 16;
    oneThird = maximum / 3;
    twoThirds = (maximum * 2) / 3;
    current = health->current;
    if (current < oneThird)
        tier = 2;
    else
        tier = current < twoThirds;
    state = object->state;
    if (tier != (int32_t)((state & 0xF00) >> 8)) {
        object->state = (state & ~0xF00u) | ((uint32_t)tier << 8);
        if (tier == 1)
            SF3ObjVehSpawnLinkedFire((struct VehicleSpawnObject *)object);
    }
}

/* SF3 unit: obj_veh_mode_allowed | SF3ObjVehModeAllowed */
#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

typedef struct {
    uint8_t reserved[74];
    int16_t link;
} ObjectRecord;

extern const ObjectRecord *gameObjectsInfo;

uint8_t SF3ObjVehModeAllowed(uint8_t *raw, int mode)
{
    const VehicleObject *object = (const VehicleObject *)raw;
    int allowed = 0;

    if (mode == 37 || mode == 44 ||
        ((unsigned)mode - 32 < 2 && gameObjectsInfo[object->id].link == 0))
        allowed = 1;
    return allowed;
}

/* SF3 unit: obj_veh_mark_part | SF3ObjVehMarkPart */
#include <stdint.h>

void SF3ObjVehMarkPart(uint8_t *part, void *arg)
{
    (void)arg;
    part[36] |= 0x80;
}

/* SF3 unit: obj_veh_clear_part_damage | SF3ObjVehClearPartDamage */
#include <stdint.h>

extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);

void SF3ObjVehClearPartDamage(uint8_t *part, void *arg)
{
    (void)arg;
    ObjectRemoveAndIgnoreBulletHoles(part);
}

/* SF3 unit: obj_veh_destroy | SF3ObjVehDestroy */
#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

extern uint8_t *gameObjectsInfo;
extern VehicleObject **gGobjArray;
extern void ObjectForceAnimDisplayState(VehicleObject *, int32_t);
extern void DamageGOBJDestroy(VehicleObject *, VehicleObject *, int16_t);

void SF3ObjVehDestroy(VehicleObject *object, int32_t attackerId)
{
    VehicleObject *attacker;
    int32_t id = object->id;
    int32_t recordOffset;
    int32_t kind;
    int32_t argument = attackerId;
    int32_t source;
    int32_t otherKind;

    recordOffset = id * 19;
    kind = gameObjectsInfo[recordOffset * 4 + 0x2A];
    source = argument;
    if (kind != 58) {
        otherKind = 36;
        if (kind != otherKind)
            goto lookup;
    }
    ObjectForceAnimDisplayState(object, 0);
lookup:
    if (source != -1) {
        int32_t offset = source * 4;
        VehicleObject **slot;
        slot = (VehicleObject **)((uint32_t)offset + (uintptr_t)gGobjArray);
        attacker = *slot;
    } else {
        attacker = 0;
    }
    DamageGOBJDestroy(object, attacker, 16);
}

/* SF3 unit: obj_veh_destroy_nearby | SF3ObjVehDestroyNearby */
#include <stdint.h>

typedef struct {
    int32_t axes[4];
} Position;

typedef struct {
    uint8_t reserved[8];
    int16_t health;
} VehicleDamageState;

typedef struct {
    uint8_t reserved[12];
    const Position *position;
    uint8_t reserved2[8];
    const VehicleDamageState *damage;
} VehicleObject;

extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *, const int32_t *, int32_t *);
extern void DamageGOBJDestroy(void *, void *, int16_t);

void SF3ObjVehDestroyNearby(VehicleObject *vehicle, void *owner, const int32_t *position)
{
    Position origin = *vehicle->position;
    int32_t distance;

    EGSGeometry_GetFuzzyDistancePoint2Point(origin.axes, position, &distance);
    if (distance <= 640 && vehicle->damage->health > 0)
        DamageGOBJDestroy(vehicle, owner, 18);
}

/* SF3 unit: obj_veh_crash | SF3ObjVehCrash */
/* Adapted from SF2 src/recovered/bnr_obj_veh_crash.c, SF3ObjVehCrash.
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
typedef struct { int32_t x,y,z,pad; } SfSpVec;
extern uint8_t *gameObjectsInfo;
extern uint32_t *gGobjArray;
extern uint8_t gMultiPlayerFlag;
extern void MovementBasicInfoReset(uint32_t *, int32_t);
extern int32_t EGSMathFIXMul(int32_t, int32_t);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

/* The loader passes the base of OBJ_VEH in S7. */
#ifdef SF_PS1_MATCHING
register const uint8_t *module __asm__("$23");
#define VEH_REG(reg) __asm__(reg)
#else
extern const uint8_t *module;
#define VEH_REG(reg)
#endif

void SF3ObjVehCrash(uint8_t *obj, int32_t path, int32_t attackerId)
{
#define PTR(p,off) (*(uint8_t **)((p) + (off)))
#define WORD(p,off) (*(int32_t *)((p) + (off)))
#define ID (*(int16_t *)(obj + 2))
#define INFO(off) (*(int16_t *)(gameObjectsInfo + ID * 76 + (off)))
    typedef struct { int32_t lift, scale; } Impulse;
    extern uint8_t *gPlayerInfo[], *gPlayer2Info[];
    extern void SF3ObjVehSetDisplayMode(uint8_t *, int32_t);
    extern void SF3ObjVehHideParticleFire(uint8_t *);
    extern void SF3ObjVehDestroyNearby(uint8_t *, uint8_t *, int32_t *);
    extern void ObjectExplosion(int32_t *, int32_t, int32_t);
    extern uint8_t *ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void ObjectMedFireSndStart(uint8_t *);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int32_t, int32_t (*)(), void (*)());
    extern int32_t ObjectVehiclePartsCheck(uint8_t *, int32_t);
    extern void MovementAddGobj(uint8_t *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern int32_t rand(void);
    SfSpVec spin, position, origin;
    Impulse table[8];
    Impulse *impulse;
    int32_t source, index, bits, x, z, id;

    int32_t attacker;
    register int32_t sourceId VEH_REG("$6") = attackerId;

    (void)path;
    {
        uint8_t *frame = PTR(PTR(obj, 8), 12);
        int32_t y, z;
        int32_t first = WORD(frame, 20);
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(first), "=r"(sourceId) : "0"(first), "1"(sourceId));
#endif
        attacker = sourceId;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(attacker), "=r"(first) : "0"(attacker), "1"(first));
#endif
        position.x = first;
        y = WORD(frame, 24);
        position.y = y;
        z = WORD(frame, 28);
        position.y = -y;
        position.z = z;
    }
    obj[0] |= 128;
    SF3ObjVehSetDisplayMode(obj, 3);
    if (*(uint32_t *)(obj + 4) & 0xf00)
        SF3ObjVehHideParticleFire(obj);
    ObjectExplosion(&position.x, 4096, attacker);
    if (!(obj[1] & 128) && (INFO(74) & 2)) {
        SF3ObjVehDestroyNearby(gPlayerInfo[0], obj, &position.x);
        if (gMultiPlayerFlag)
            SF3ObjVehDestroyNearby(gPlayer2Info[0], obj, &position.x);
    }
    ParticleFireShow(ID, &position.x, 2730, 2);
    SysPlaySong(0, 13, obj, 0);
    source = INFO(72);
    if (source != -1) {
        uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[source];
        other[0] |= 64;
        ObjectMedFireSndStart(other);
    }
    {
        register uint8_t *parent VEH_REG("$4") = obj;
        int32_t (*check)() = ObjectVehiclePartsCheck;
        register const uint8_t *destroy VEH_REG("$7");
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(parent), "=r"(check) : "0"(parent), "1"(check));
#endif
        destroy = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(destroy) : "0"(destroy));
#endif
        destroy += 0xe28;  /* SF3ObjVehDestroy */
        ObjectHierarchialPartsProcessing(parent, attacker, check, (void (*)())destroy);
    }
    MovementAddGobj(obj);
    {
        uint32_t flags = obj[0];
        uint8_t *model = PTR(obj, 8);
        int32_t y, z;
        obj[0] = flags | 8;
        model = PTR(model, 12);
        origin.x = WORD(model, 20);
        y = WORD(model, 24);
        origin.y = y;
        z = WORD(model, 28);
        origin.y = -y;
        origin.z = z;
        *(SfSpVec *)(PTR(obj, 12) + 64) = origin;
    }
    ObjectRemoveAndIgnoreBulletHoles(obj);
    {
        register uint8_t *parent VEH_REG("$4") = obj;
        register const uint8_t *check VEH_REG("$6");
        register const uint8_t *clear VEH_REG("$7");
        check = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(check) : "0"(check));
#endif
        check += 0xd88;  /* SF3ObjVehModeAllowed */
        clear = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(clear) : "0"(clear));
#endif
        clear += 0xe08;  /* SF3ObjVehClearPartDamage */
        ObjectHierarchialPartsProcessing(parent, 0, (int32_t (*)())check, (void (*)())clear);
    }
    {
        register Impulse *dest VEH_REG("$7") = table;
        register const uint8_t *base VEH_REG("$6");
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(dest) : "0"(dest));
#endif
        base = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(base) : "0"(base));
#endif
        base += 0x2d68;
        {
            typedef struct { Impulse item[8]; } Impulses;
            *(Impulses *)dest = *(const Impulses *)base;
        }
    }
    MovementBasicInfoReset((uint32_t *)PTR(obj, 12), 0);
    MovementBasicInfoReset((uint32_t *)(PTR(obj, 12) + 128), 0);
    index = rand() & 3;
    /* SF3 always selects the second group of four impulses. */
    index += 4;
    {
        int32_t offset = index * sizeof(Impulse);
        uint8_t *base;
        base = (uint8_t *)table;
        impulse = (Impulse *)(base + offset);
    }
    spin.x = spin.z = 0;
    spin.y = impulse->lift;
    WORD(PTR(obj, 12), 112) += spin.x;
    WORD(PTR(obj, 12), 116) += spin.y;
    WORD(PTR(obj, 12), 120) += spin.z;
    bits = rand();
    x = (bits & 1) ? 1 : -1;
    z = (bits & 2) ? 1 : -1;
    spin.x = x * 2896;
    spin.y = 0;
    spin.z = z * 2896;
    {
        int32_t scaled = EGSMathFIXMul(spin.x, impulse->scale);
        int32_t factor = impulse->scale;
        spin.x = scaled;
        spin.y = EGSMathFIXMul(spin.y, factor);
    }
    spin.z = EGSMathFIXMul(spin.z, impulse->scale);
    PTR(obj, 12)[257] = 7;
    WORD(PTR(obj, 12), 240) += spin.x;
    WORD(PTR(obj, 12), 244) += spin.y;
    WORD(PTR(obj, 12), 248) += spin.z;
    id = ID;
    SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
#undef INFO
#undef ID
#undef WORD
#undef PTR
}

/* SF3 unit: obj_veh_hide_callback | SF3ObjVehHideCallback */
#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
} VehicleObject;

extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjVehHideCallback(VehicleObject *object)
{
    int32_t id = object->id;

    object->flags &= (uint8_t)~32;
    SysPostMessage(16, 2, id, id, 0, 0, 0, 0);
}

/* SF3 unit: obj_veh_hide_queue | SF3ObjVehHideAndQueue */
#include <stdint.h>

/* The native BNR dispatcher supplies the module base in S7. */
register const uint8_t *module __asm__("$23");

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

extern void ObjectVehicleAnimDisplayState(VehicleObject *, int32_t);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void SysExeTickQueueTimer(const void *, uint32_t, void *);

void SF3ObjVehHideAndQueue(VehicleObject *object, uint32_t flags)
{
    if (flags & 4) {
        register const uint8_t *callback __asm__("$4");
        ObjectVehicleAnimDisplayState(object, 0);
        SysPostMessage(23, 2, object->id, object->id, 0, 0, 0, 0);
        callback = module;
        __asm__("" : "=r"(callback) : "0"(callback));
        SysExeTickQueueTimer(callback + 0x13c8, 4, object);
    }
}

/* SF3 unit: obj_veh_update_path | SF3ObjVehUpdatePath */
/* Adapted from SF2 src/recovered/bnr_obj_veh_path_update.c, OBJ_VEH_10DC.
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

#ifdef SF_PS1_MATCHING
#define VEH_REG(reg) __asm__(reg)
#else
#define VEH_REG(reg)
#endif


extern int32_t snd_GetDopplerPitchMod(int32_t);
extern int32_t GameVelocityToMilesPerHour(int32_t);

void SF3ObjVehUpdatePath(uint8_t *gobj, int32_t path, uint32_t flags, uint8_t *reached, uint8_t *done)
{
    extern uint8_t *gPlayerInfo;
    extern uint32_t mSndBankList[];
    extern uint8_t sf3VehiclePathData[];
    extern void snd_SetSoundPitchBend(uint8_t *bank, int32_t sound, int16_t bend);
    extern int32_t snd_GetSoundPitch(uint8_t *bank, int32_t sound, int32_t voice);
    extern void snd_SetSoundPitch(uint32_t bank, int32_t sound, int32_t pitch);
    /* The PS1 caller passes a full register holding a boolean, as in OBJ_ROT. */
#ifdef SF_PS1_MATCHING
    extern int32_t MovementCalculateApproachSpeed(uint8_t *, uint8_t *, uint32_t);
#else
    extern int32_t MovementCalculateApproachSpeed(uint8_t *, uint8_t *, uint8_t);
#endif
    extern int32_t SF3ObjVehDrive(uint8_t *gobj, int32_t path, uint32_t flags, void *data, int32_t a, int32_t b,
                             int32_t c, int32_t d, uint8_t *reached, uint8_t *done, int32_t e);
    extern void SF3ObjVehHideAndQueue(uint8_t *gobj, uint32_t flags);
    uint8_t *player = gPlayerInfo;
    int32_t sound = gobj[1] & 0x7F;
    uint32_t bank = mSndBankList[0];
    register uint32_t driving VEH_REG("$21");
    register uint32_t state VEH_REG("$2") =
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 0x20) + 0xF4) + 0x1D8) == 0x12;
#ifdef SF_PS1_MATCHING
    __asm__("" : "=r"(state) : "0"(state));
#endif
    driving = state;
    if (sound) {
        int32_t doppler;
        snd_SetSoundPitchBend((uint8_t *)(uintptr_t)bank, sound, (gobj[6] * 0x7FFF) >> 4);
        doppler = snd_GetDopplerPitchMod(GameVelocityToMilesPerHour(MovementCalculateApproachSpeed(gobj, player, driving)));
        snd_SetSoundPitch(bank, sound, snd_GetSoundPitch((uint8_t *)(uintptr_t)bank, sound, -1) + doppler);
    }
    SF3ObjVehDrive(gobj, path, flags, sf3VehiclePathData, 4, (flags & 4) ? 2 : 0, -1, -1, reached, done, 0);
    if (*done)
        SF3ObjVehHideAndQueue(gobj, flags);
}

/* SF3 unit: obj_veh_stop_loop | SF3ObjVehStopLoop */
#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

typedef struct {
    uint8_t reserved[42];
    uint8_t category;
    uint8_t reserved2[31];
    int16_t subtype;
} VehicleRecord;

extern VehicleRecord *gameObjectsInfo;
extern uint8_t *mSndBankList[];
extern int32_t ObjectGetSong(int32_t, int32_t, int32_t, int32_t *, int32_t *);
extern int32_t snd_IsSoundALooper(uint8_t *, int32_t);
extern void SysStopSong(int32_t, int32_t);

void SF3ObjVehStopLoop(VehicleObject *object)
{
    int32_t bank = -1;
    int32_t song = -1;
    VehicleRecord *record = (VehicleRecord *)((uintptr_t)(object->id * (int32_t)sizeof(*record))
                                              + (uintptr_t)gameObjectsInfo);

    ObjectGetSong(record->category, record->subtype, 2, &bank, &song);
    if (bank != -1 && song != -1 && snd_IsSoundALooper(mSndBankList[bank], song))
        SysStopSong(bank, song);
}

/* SF3 unit: obj_veh_start_sound | SF3ObjVehStartSoundCheck */
#include <stdint.h>

/* The native BNR dispatcher supplies the module base in S7. */
register const uint8_t *module __asm__("$23");

extern void ObjectStartAmbientSoundCheck(int32_t, int32_t, int32_t, int32_t, int32_t);
extern void SysExeTickQueueTimer(const void *callback, uint32_t ticks, void *data);

void SF3ObjVehStartSoundCheck(void *object, int32_t sound, int32_t range)
{
    register const uint8_t *callback __asm__("$4");

    ObjectStartAmbientSoundCheck(sound, range, 2, (int32_t)(uintptr_t)object, 0);
    callback = module;
    __asm__("" : "=r"(callback) : "0"(callback));
    SysExeTickQueueTimer(callback + 0x15f0, 5, object);
}

/* SF3 unit: obj_veh_drive | SF3ObjVehDrive */
/* Adapted from SF2 src/recovered/bnr_obj_veh_drive.c, OBJ_VEH_1358.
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

#ifdef SF_PS1_MATCHING
#define VEH_REG(reg) __asm__(reg)
#else
#define VEH_REG(reg)
#endif

typedef struct { int32_t x, y, z, pad; } SfSpVec;
typedef struct { SfSpVec point, normal; } SfSpPlane;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSpMatrix;
extern int32_t GTEMath_VectorNormal(const uint32_t *, uint32_t *);
extern int32_t EGSMathFIXMul(int32_t, int32_t);
extern int32_t rsin(int32_t);
extern int32_t ratan2(int32_t, int32_t);
#include <stddef.h>
extern void *memset(void *, int, size_t);

/* Follow a path segment, damping pitch and reporting approach and stop.
 * Register bindings and empty barriers preserve the PSY-Q scheduling.
 * $s7 is the heap module base and stays reserved across all calls. */
int32_t SF3ObjVehDrive(uint8_t *object, int32_t kind, uint32_t options, void *unused,
                     int32_t mode, int32_t action, int32_t startIndex, int32_t endIndex,
                     uint8_t *reached, uint8_t *done, int32_t threshold)
{
    typedef struct { int16_t x, y, z, pad; } Point;
    typedef struct { int32_t count; Point *points; } Path;
    typedef struct { int16_t x, y, z, pad; } Angles;
    typedef SfSpVec Vec;
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, Path **);
    extern int32_t EGSMath_VectorModulus(void *, int32_t *);
    extern void SF3ObjVehStartSoundCheck(void *, int32_t, int32_t);
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(Vec *, Vec *);
    extern void RotMatrixYXZ(Angles *, SfSpMatrix *);
    extern void EGSGeometry_PointProjectOnPlane(Vec *, SfSpPlane *, Vec *);
    extern void EGSFrameSetRotationMatrix(void *, void *, SfSpMatrix *);
    extern void GameSysRequestMove(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    Vec start, end, unit, angles;
    SfSpMatrix matrix;
    Vec position, size;
    struct { int32_t count; Path *path; } pathInfo;
#define path pathInfo.path
#define countOut pathInfo.count
    Vec initial, distance;
    struct { int32_t along, pad; } projection;
#define along projection.along
    Vec velocity;
    struct { int32_t speed, pad; } magnitude;
#define speed magnitude.speed
    Vec front;
    struct { int32_t dot, pad; } alignment;
#define dot alignment.dot
    union { Vec projected; struct { Angles rotation, temp; } angle; } output;
    SfSpPlane plane;
    Vec delta;
    struct { int32_t kind, pad; } saved;
#define pathKind saved.kind
    int32_t from;
    int32_t divisor;
    register int32_t first VEH_REG("$16");
    register int32_t last VEH_REG("$17");
    uint8_t *obj = object;
    uint32_t flags = options;
    uint8_t *movement;
    uint8_t *frame;
    int32_t fast;
    uint8_t reverse;
    int32_t to;
    int32_t cutoff;
    int32_t next;
    int32_t accel;
    int32_t x, y, z, offset, sizeY, ticks;
    int32_t limit;
    Vec *bounds;
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define S(p,n) (*(int16_t *)((p)+(n)))
#define V(p,n) (*(Vec *)((p)+(n)))
#define MOVE PTR(obj, 12)
#define GEAR ((*(uint32_t *)(obj+4) & 0xff0000) >> 16)
#define SET_GEAR(v) (*(uint32_t *)(obj+4) = (*(uint32_t *)(obj+4) & ~0xff0000u) | (((v)<<16)&0xff0000u))
#define GETPOS(v) do {                                \
    (v).x = W(frame, 20);                             \
    (v).y = W(frame, 24);                             \
    (v).z = W(frame, 28);                             \
    (v).y = -(v).y;                                   \
} while(0)
#define SIGN(v) ((v)>0 ? 1 : (v)>>31)
#ifdef SF_PS1_MATCHING
    __asm__("" : : "r"(flags), "r"(obj));
#endif
    (void)unused;
    (void)mode;
    pathKind = kind;

    {
        register int32_t id VEH_REG("$4") = S(obj,2);
        first = startIndex;
        last = endIndex;
        path = 0;
        movement = MOVE;
        LevelGetPathInfo(id, &countOut, &path);
    }
    {
        register int32_t missing VEH_REG("$3");
        int32_t mask;
        uint8_t *anim;
        first = (int16_t)first;
        missing = -1;
        mask = -(first != -1);
        first &= mask;
        last = (uint32_t)last << 16;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(last), "=r"(first) : "0"(last), "1"(first));
#endif
        from = first;
#ifdef SF_PS1_MATCHING
        __asm__("" : : "r"(from));
#endif
        anim = PTR(obj,8);
        frame = PTR(anim,12);
        last >>= 16;
        to = last == missing ? path->count - 1 : last;
    }
    if (W(movement,0x124) == from) {
        GETPOS(initial);
        (void)initial;
        W(MOVE,0x80) = 0;
        W(MOVE,0x84) = 0;
        W(MOVE,0x88) = 0;
        W(movement,0x124)++;
    }
    {
        int32_t firstX = W(frame,20);
        Path *route = path;
        position.x = firstX;
        position.y = W(frame,24);
        position.z = W(frame,28);
        position.y = -position.y;
        end.x = route->points[to].x;
        end.y = route->points[to].y;
        end.z = route->points[to].z;
        start.x = route->points[from].x;
        start.y = route->points[from].y;
        start.z = route->points[from].z;
    }
    unit.x = end.x - start.x;
    unit.y = end.y - start.y;
    unit.z = end.z - start.z;
    GTEMath_VectorNormal((uint32_t *)&unit, (uint32_t *)&unit);
    distance.x = end.x - position.x;
    distance.y = end.y - position.y;
    distance.z = end.z - position.z;
    x = EGSMathFIXMul(distance.x, unit.x);
    y = EGSMathFIXMul(distance.y, unit.y);
    z = EGSMathFIXMul(distance.z, unit.z);

    bounds = *(Vec **)(PTR(obj,8)+16);
    size.x = bounds[1].x - bounds[0].x;
    size.y = bounds[1].y - bounds[0].y;
    size.z = bounds[1].z - bounds[0].z;
    along = x+y+z;
    limit = W(movement,0x140) << 12;
    velocity = V(MOVE,0x70);
    EGSMath_VectorModulus(&velocity,&speed);
    /* SF3 selects fast mode unconditionally. Retail still contains the
     * slower braking calculation behind the branch at OBJ_VEH +0x19B0. */
    fast = 1;
#ifdef SF_PS1_MATCHING
    __asm__("" : "=r"(fast) : "0"(fast));
#endif
    if (!fast) {
        int32_t scale = 11;
#ifdef SF_PS1_MATCHING
        __asm__("" : : "r"(flags) : "$19", "$22");
#endif
        scale = limit * scale;
        divisor = 12;
        cutoff = scale / 8192;
    } else {
        divisor = 1;
        cutoff = 0;
    }

    if ((along < cutoff || along <= 0) && action != 2) {
        uint32_t gear;

        next = speed - (W(movement,0x140)<<12)/divisor;
        {
            int32_t clamped = speed;
            if (next < clamped)
                clamped = next;
            next = clamped;
        }
        {
            int32_t positive = next > 0;
            next &= -positive;
        }
        accel = next - speed;
        gear = GEAR;
        if (gear) {
            if (gear==3)
                SF3ObjVehStartSoundCheck(obj,pathKind,flags);
            {
                uint32_t old = *(uint32_t *)(obj+4);
                register uint32_t clear VEH_REG("$5") = ~0xff0000u;
                register uint32_t lowered VEH_REG("$2") = old & 0xff0000u;
                old &= clear;
                lowered = (lowered - 0x10000) & 0xff0000u;
                old |= lowered;
                *(uint32_t *)(obj+4) = old;
            }
        }
    } else {
        int32_t top = W(movement,0x140) << 12;
        accel = top - speed;
        if (flags & 2) {
            register int32_t requested VEH_REG("$3") = accel;
            if (top < requested)
                requested = top;
            accel = requested;
        } else {
            int32_t requested = accel;
            if (top/60 < requested)
                requested = top/60;
            accel = requested;
        }
        next = speed + accel;
        if (!(obj[0] & 128)) {
            if (GEAR<16 && !(flags&4)) {
                uint32_t raised = GEAR+1;
                SET_GEAR(raised);
                if (GEAR==16)
                    obj[0] |= 128;
            }
        } else if (GEAR >= 4) {
            uint32_t lowered = GEAR-1;
            SET_GEAR(lowered);
        }
    }
    {
        int32_t pitch, rate, previous, step;
        int32_t signPitch;
        register int32_t signRate VEH_REG("$2");
        int32_t force;
        rate = W(MOVE,0xa0);
        pitch = W(MOVE,0x80);
        front.x = S(frame,4);
        front.y = S(frame,10);
        front.z = S(frame,16);
        front.y = -front.y;
        dot = front.x*unit.x + front.y*unit.y + front.z*unit.z;
        reverse = dot < 0;

        force = (-7 * accel)/8;
        if (reverse)
            force = -force;
        force += -((pitch<<12)+rate+force)/4;
        previous = force;
        force += -(rate + force)/64;
        if (!force)
        {
            int32_t sign = SIGN(previous);
            force = sign;
        }
        rate = (W(MOVE,0xa0) += force);
        step = rate/4096;
        {
            int32_t sign = SIGN(pitch);
            signPitch = sign;
        }
        {
            register int32_t sign VEH_REG("$2") = SIGN(rate);
            signRate = sign;
        }
        if (!step && pitch && signRate != signPitch)
            step = signRate;
        W(MOVE,0x80) += step;
    }
    angles.y = ratan2(unit.x, unit.z);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&unit,&angles);
    angles.z = 0;
    if (reverse)
        angles.y = -angles.y;
    angles.x = W(MOVE,0x80);
    memset(&output.angle.temp,0,8);
    output.angle.temp.x = angles.x;
    output.angle.temp.y = angles.y;
    output.angle.temp.z = angles.z;
    output.angle.rotation = output.angle.temp;
    RotMatrixYXZ(&output.angle.rotation,&matrix);
    V(MOVE,0xc0) = V(MOVE,0x80) = angles;
    {
        int32_t largest = size.y;
        int32_t depth = size.z;
        register int32_t width VEH_REG("$5") = size.x;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(largest), "=r"(depth), "=r"(width) : "0"(largest), "1"(depth), "2"(width));
#endif
        sizeY = width;
        if (largest < depth)
            largest = depth;
        if (sizeY < largest)
            sizeY = largest;
    }
    {
        register int32_t product VEH_REG("$2");
        if (rsin(angles.x)>=0) {
            product = sizeY * rsin(angles.x);
        } else {
            product = sizeY * -rsin(angles.x);
        }

        offset = product / 2;
    }
    offset /= 8;
    offset /= 4096;
    plane.point = position;
    plane.normal = unit;
    EGSGeometry_PointProjectOnPlane(&end,&plane,&output.projected);
    offset = output.projected.y + offset - position.y;
    delta.x = EGSMathFIXMul(unit.x,next);
    delta.y = EGSMathFIXMul(unit.y,next);
    delta.z = EGSMathFIXMul(unit.z,next);
    V(MOVE,0x70) = delta;
    delta.x /= 4096;
    delta.y /= 4096;
    delta.z /= 4096;
    delta.y = offset;
    V(movement,0x144) = delta;
    EGSFrameSetRotationMatrix(frame,0,&matrix);
    GameSysRequestMove(obj);
    *reached = 0;
    *done = 0;
    if (action==2 && along<=0) {
        *reached = 1;
        *done = 1;
        PathSetPositionToPoint(obj,from);
        return 1;
    }
    {
        int32_t top = W(movement,0x140)<<12;
        if (along > cutoff) {
            ticks = ((along-cutoff)<<12)/top;
            ticks += divisor;
        } else if (speed)
            ticks = ((along<<13)/speed)/4096 + 1;
        else
            ticks = 0;
    }
    if ((along<=cutoff && !speed) || threshold >= ticks)
        *reached = 1;
    if (along<=cutoff && !speed) {
        int32_t rate = W(MOVE,0xa0);
        if (rate<0) rate = -rate;
        if (rate<922) {
            int32_t pitch = W(MOVE,0x80);
            if (pitch<0) pitch = -pitch;
            if (pitch<2) {
                *done = 1;
                W(MOVE,0xa0) = 0;
                W(MOVE,0xa4) = 0;
                W(MOVE,0xa8) = 0;
            }
        }
    }
    return 1;
#undef pathKind
#undef countOut
#undef path
#undef along
#undef speed
#undef dot
#undef SIGN
#undef GETPOS
#undef SET_GEAR
#undef GEAR
#undef MOVE
#undef V
#undef S
#undef W
#undef PTR
}

/* SF3 unit: obj_veh_read_mode | SF3ObjVehReadMode */
#include <stdint.h>

typedef struct {
    uint8_t pad00[8];
    int16_t field08;
} VehicleLink;

typedef struct VehicleReadModeObject {
    uint8_t pad00[4];
    uint32_t flags;
    uint8_t pad08[16];
    VehicleLink *link;
} VehicleObject;

int32_t SF3ObjVehReadMode(const VehicleObject *object, int32_t raw)
{
    int32_t mode = (object->flags & 0xf000) >> 12;

    if (!raw && object->link->field08 > 0 && mode >= 2)
        mode = 1;
    return mode;
}

/* SF3 unit: obj_veh_place_fire | SF3ObjVehPlaceFire */
#include <stdint.h>

extern void ParticleFireMove(int16_t, int32_t *);
extern void ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);

void SF3ObjVehPlaceFire(int16_t id, int32_t *position, int32_t size, int32_t type, uint8_t active)
{
    if (active)
        ParticleFireMove(id, position);
    else
        ParticleFireShow(id, position, size, type);
}

/* SF3 unit: obj_veh_update_fire | SF3ObjVehUpdateFire */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_veh_link_particles.c
 * at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

struct VehicleReadModeObject;
extern int32_t SF3ObjVehReadMode(const struct VehicleReadModeObject *gobj, int32_t force);
/* Already sign- or zero-extended into ABI words by this caller. */
extern void placeFireWords(int32_t index, int32_t *position,
                           int32_t value, int32_t mode, int32_t move)
    __asm__("SF3ObjVehPlaceFire");

void SF3ObjVehUpdateFire(uint8_t *gobj, int32_t modeArg, uint8_t moveArg)
{
    int32_t local[4], world[4];
    struct {
        int32_t mode, pad0;
        uint8_t move, pad1[7];
        SfFrame *frame;
        int32_t pad2;
    } state;
    int32_t value = 4096;
    register uint8_t *info __asm__("$3");
    register SfFrame *frame __asm__("$3");
    register int32_t kind __asm__("$4");
    register int32_t count __asm__("$22");
    register int32_t link __asm__("$18");
    register int32_t i __asm__("$19");
    register int32_t slot __asm__("$17");
    register int32_t id __asm__("$16");
    register int32_t finished __asm__("$2");
    register uint8_t *point __asm__("$8");
    register int32_t *loopWorld __asm__("$21");

    __asm__("" : "=r"(value) : "0"(value));
    state.mode = modeArg;
    state.move = moveArg;
    __asm__("" : : "m"(state) : "memory");
    info = *(uint8_t **)(gobj + 8);
    kind = gobj[38];
    __asm__("" : "=r"(info), "=r"(kind) : "0"(info), "1"(kind));
    frame = *(SfFrame **)(info + 12);
    state.frame = frame;
    if (kind != 17)
        value = 1024;
    count = SF3ObjVehReadMode((const struct VehicleReadModeObject *)gobj, state.mode);
    if (count != 0) {
        link = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72);
        __asm__("" : "=r"(link) : "0"(link));
        if (count > 0) {
            i = 1;
            __asm__("" : "=r"(i) : "0"(i), "r"(link));
            loopWorld = world;
            __asm__("" : "=r"(loopWorld) : "0"(loopWorld), "r"(i));
            slot = link * 4;
            __asm__("" : "=r"(slot) : "0"(slot));
            do {
                register uint32_t *input __asm__("$4") = (uint32_t *)local;
                register int32_t zero __asm__("$6");
                register SfAddress *objects __asm__("$2");
                register int32_t joint __asm__("$3");
                register int32_t option __asm__("$2");
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                register int32_t *output __asm__("$7");
                register SfFrame *parent __asm__("$5");
                register int32_t particleId __asm__("$4");
                register int32_t *position __asm__("$5");
                register int32_t callMode __asm__("$7");
                register int32_t callMove __asm__("$2");
                __asm__("" : "=r"(slot), "=r"(input) : "0"(slot), "1"(input) : "memory");
                objects = gGobjArray;
                __asm__ volatile("" : : "r"(objects));
                zero = 0;
                __asm__ volatile("" : "=r"(zero) : "0"(zero), "r"(objects));
                point = *(uint8_t **)(slot + (uintptr_t)objects);
                parent = state.frame;
                __asm__("" : "=r"(point), "=r"(parent) : "0"(point), "1"(parent));
                joint = *(int16_t *)(point + 2);
                id = *(uint16_t *)(gobj + 2);
                __asm__("" : "=r"(joint), "=r"(id) : "0"(joint), "1"(id));
                option = *(int16_t *)(gameObjectsInfo + joint * 76 + 74);
                __asm__ volatile("" : "=r"(option) : "0"(option));
                output = loopWorld;
                __asm__ volatile("" : "=r"(option), "=r"(output) : "0"(option), "1"(output));
                local[0] = option;
                y = *(int16_t *)(point + 4);
                __asm__ volatile("" : "=r"(y) : "0"(y));
                id &= 0xfff;
                __asm__ volatile("" : "=r"(y), "=r"(id) : "0"(y), "1"(id));
                local[1] = y;
                option = i & 0xf;
                __asm__("" : "=r"(option) : "0"(option));
                ++i;
                __asm__("" : "=r"(i) : "0"(i));
                id |= option << 12;
                id = (uint32_t)id << 16;
                __asm__("" : "=r"(id) : "0"(id));
                z = *(int16_t *)(point + 6);
                __asm__("" : "=r"(z) : "0"(z));
                id >>= 16;
                __asm__("" : "=r"(id), "=r"(z) : "0"(id), "1"(z));
                local[2] = z;
                EGSFrameTransformPoint(input, parent, (const SfFrame *)(uintptr_t)zero,
                                       (uint32_t *)output);
                particleId = id;
                position = loopWorld;
                __asm__("" : "=r"(particleId), "=r"(position) : "0"(particleId), "1"(position) : "memory");
                callMode = state.mode;
                callMove = state.move;
                __asm__("" : "=r"(callMode), "=r"(callMove) : "0"(callMode), "1"(callMove));
                placeFireWords(particleId, position, value, callMode, callMove);
                {
                    register int32_t offset __asm__("$17") = 4 * (slot + link) - link;
                    register uint8_t *globalRecords __asm__("$2");
                    register uint8_t *records __asm__("$17");
                    __asm__("" : "=r"(offset) : "0"(offset) : "memory");
                    globalRecords = gameObjectsInfo;
                    __asm__("" : "=r"(offset), "=r"(globalRecords) : "0"(offset), "1"(globalRecords));
                    records = (uint8_t *)((uint32_t)offset * 4 + (uintptr_t)globalRecords);
                    __asm__("" : "=r"(records) : "0"(records));
                    finished = count < i;
                    link = *(int16_t *)(records + 72);
                    __asm__("" : "=r"(link), "=r"(finished) : "0"(link), "1"(finished));
                }
                slot = link * 4;
            } while (!finished);
        }
    } else {
        uint8_t *base;
        register int32_t mode __asm__("$7");
        register int32_t *fallbackWorld __asm__("$5") = world;
        __asm__ volatile("" : "=r"(fallbackWorld) : "0"(fallbackWorld) : "memory");
        base = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
        mode = state.mode;
        __asm__("" : "=r"(mode) : "0"(mode));
        world[0] = *(int32_t *)(base + 20);
        world[1] = *(int32_t *)(base + 24);
        world[2] = *(int32_t *)(base + 28);
        world[1] = -world[1];
        placeFireWords(*(int16_t *)(gobj + 2), fallbackWorld, value, mode, state.move);
    }
}

/* SF3 unit: obj_veh_enable_fire | SF3ObjVehEnableFire */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_2120 in
 * src/recovered/bnr_obj_veh.c at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

extern void SF3ObjVehUpdateFire(uint8_t *object, int32_t mode, uint8_t flag);

uint8_t SF3ObjVehEnableFire(uint8_t *object, int32_t mode)
{
    if (!(object[0] & 0x10)) {
        object[0] |= 0x10;
        SF3ObjVehUpdateFire(object, mode, 0);
        return 1;
    }
    return 0;
}

/* SF3 unit: obj_veh_disable_fire | SF3ObjVehDisableFire */
#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
} VehicleObject;

extern int32_t SF3ObjVehReadMode(const VehicleObject *, int32_t);
extern void ParticleFireHide(int16_t);

int32_t SF3ObjVehDisableFire(VehicleObject *object, int32_t raw)
{
    int32_t count;
    int32_t index;
    uint32_t flags;

    flags = object->flags;
    if (flags & 16) {
        object->flags = flags & ~16;
        count = SF3ObjVehReadMode(object, raw);
        if (count) {
            index = 1;
            while (index <= count) {
                uint32_t id = (uint16_t)object->id;
                uint32_t slot = index++ & 15;
                ParticleFireHide((int16_t)((id & 0xFFF) | (slot << 12)));
            }
        } else {
            ParticleFireHide(object->id);
        }
        return 1;
    }
    return 0;
}

/* SF3 unit: obj_veh_start_fire_sound | SF3ObjVehStartFireSound */
#include <stdint.h>

typedef struct {
    uint8_t reserved[38];
    uint8_t kind;
} VehicleObject;

extern uint8_t SF3ObjVehEnableFire(uint8_t *, int32_t);
extern void ObjectSmallFireSndStart(VehicleObject *);
extern void ObjectMedFireSndStart(VehicleObject *);

void SF3ObjVehStartFireSound(VehicleObject *object)
{
    uint8_t kind;

    if (SF3ObjVehEnableFire((uint8_t *)object, 2)) {
        kind = object->kind;
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(object);
            else
                ObjectMedFireSndStart(object);
        }
    }
}

/* SF3 unit: obj_veh_stop_fire_sound | SF3ObjVehStopFireSound */
#include <stdint.h>

typedef struct {
    uint8_t reserved[38];
    uint8_t kind;
} VehicleObject;

extern int32_t SF3ObjVehDisableFire(VehicleObject *, int32_t);
extern void ObjectSmallFireSndStop(VehicleObject *);
extern void ObjectMedFireSndStop(VehicleObject *);

void SF3ObjVehStopFireSound(VehicleObject *object)
{
    uint8_t kind;

    if ((uint8_t)SF3ObjVehDisableFire(object, 2)) {
        kind = object->kind;
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(object);
            else
                ObjectMedFireSndStop(object);
        }
    }
}

/* SF3 unit: obj_veh_start_linked_fire | SF3ObjVehStartLinkedFire */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_22E4 in
 * src/recovered/bnr_obj_veh.c at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern void ObjectSmallFireSndStart(uint8_t *object);
extern void SF3ObjVehStartFireSound(uint8_t *object);
struct VehicleSpawnObject;
extern void SF3ObjVehSpawnLinkedFire(struct VehicleSpawnObject *object);

void SF3ObjVehStartLinkedFire(uint8_t *object, int32_t flags)
{
    if (!(flags & 8)) {
        int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 72);
        if (index != -1) {
            uint8_t *fire = gGobjArray[index];
            *(int16_t *)(*(uint8_t **)(fire + 24) + 8) = 1;
            fire[39] &= ~2;
            ObjectSmallFireSndStart(fire);
        } else {
            SF3ObjVehStartFireSound(object);
        }
    } else {
        SF3ObjVehSpawnLinkedFire((struct VehicleSpawnObject *)object);
    }
}

/* SF3 unit: obj_veh_stop_linked_fire | SF3ObjVehStopLinkedFire */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_2394 in
 * src/recovered/bnr_obj_veh.c at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

extern uint8_t *gameObjectsInfo;
extern void ObjectSmallFireSndStop(uint8_t *object);
extern void SF3ObjVehStopFireSound(uint8_t *object);
extern void SF3ObjVehHideParticleFire(uint8_t *object);

void SF3ObjVehStopLinkedFire(uint8_t *object, int32_t flags)
{
    if (!(flags & 8)) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 72) != -1) {
            ObjectSmallFireSndStop(object);
        } else {
            SF3ObjVehStopFireSound(object);
        }
    } else {
        SF3ObjVehHideParticleFire(object);
    }
}

/* SF3 unit: obj_veh_spawn_linked_fire | SF3ObjVehSpawnLinkedFire */
#include <stdint.h>

typedef struct {
    uint8_t reserved[20];
    int32_t position[3];
} VehicleTransform;

typedef struct {
    uint8_t reserved[12];
    VehicleTransform *transform;
} VehicleModel;

typedef struct VehicleSpawnObject {
    uint8_t flags[2];
    int16_t id;
    uint8_t reserved[4];
    VehicleModel *model;
} VehicleObject;

extern uint8_t *gameObjectsInfo;
extern VehicleObject **gGobjArray;
extern int16_t sf_level_index_8012E2C4;
extern void ParticleFireShow(int16_t id, int32_t *position, int32_t size, int32_t type);

void SF3ObjVehSpawnLinkedFire(VehicleObject *vehicle)
{
    uint8_t *record;
    int32_t linked;
    int32_t position[4];
    volatile int32_t modelOffset[4];
    int32_t size;
    VehicleTransform *transform;
    int32_t x, y, negY, z;
    int32_t kind, level;

    record = (uint8_t *)((uint32_t)(vehicle->id * 76) + (uintptr_t)gameObjectsInfo);
    linked = *(int16_t *)(record + 72);
    if (linked == -1)
        return;
    transform = gGobjArray[linked]->model->transform;
    kind = record[42];
    x = transform->position[0];
    position[0] = x;
    y = transform->position[1];
    size = 1228;
    negY = -y;
    position[1] = y;
    z = transform->position[2];
    level = sf_level_index_8012E2C4;
    position[1] = negY;
    position[2] = z;
    if (level == 10) {
        uint8_t *frame;
        uint32_t first, third;
        int32_t second, signedFirst, scaledFirst;
        int32_t xAdjusted, yAdjusted, zAdjusted;

        if (kind != 96)
            goto show;
        frame = (uint8_t *)vehicle->model->transform;
        first = *(uint16_t *)(frame + 4);
        size = 4096;
        first <<= 16;
        signedFirst = (int32_t)first >> 16;
        scaledFirst = (int32_t)first >> 20;
        modelOffset[0] = signedFirst;
        second = *(int16_t *)(frame + 10);
        xAdjusted = x + scaledFirst;
        modelOffset[1] = second;
        third = *(uint16_t *)(frame + 16);
        second = -second;
        modelOffset[1] = second;
        yAdjusted = negY + (second >> 4);
        position[0] = xAdjusted;
        position[1] = yAdjusted;
        third <<= 16;
        modelOffset[2] = (int32_t)third >> 16;
        zAdjusted = z + ((int32_t)third >> 20);
        position[2] = zAdjusted;
    }
show:
    ParticleFireShow((uint16_t)vehicle->id & 0xFFF, position, size, 0);
}

/* SF3 unit: obj_veh_hide_particle_fire | SF3ObjVehHideParticleFire */
#include <stdint.h>

extern uint8_t *gameObjectsInfo;
extern void ParticleFireHide(int32_t);

void SF3ObjVehHideParticleFire(uint8_t *object)
{
    int16_t id = *(int16_t *)(object + 2);

    if (*(const int16_t *)(gameObjectsInfo + id * 76 + 72) == -1)
        return;
    ParticleFireHide(id & 0xFFF);
}

/* SF3 unit: obj_veh_destroy_contact | SF3ObjVehDestroyContact */
#include <stdint.h>

extern uint8_t gNotKilledByMovingObject;
extern uint8_t playerOnFireFlag __asm__("D_801223DC");
extern void *gPlayerInfo;
extern void *gPlayer2Info;
extern void DamageGOBJDestroy(void *, void *, int16_t);

void SF3ObjVehDestroyContact(void *vehicle, void *target)
{
    if (gNotKilledByMovingObject) {
        if (target == gPlayerInfo || target == gPlayer2Info) {
            uint8_t on_fire = playerOnFireFlag;

            gNotKilledByMovingObject = 0;
            if (on_fire)
                playerOnFireFlag = 2;
        }
        DamageGOBJDestroy(target, vehicle, 18);
    }
}

/* SF3 unit: obj_veh_post_nearby | SF3ObjVehPostNearby */
#include <stdint.h>

typedef struct {
    int32_t axes[4];
} Position;

typedef struct {
    uint8_t reserved[8];
    int16_t health;
} PlayerVitals;

typedef struct {
    uint8_t reserved[2];
    int16_t id;
    uint8_t reserved2[8];
    const Position *position;
    uint8_t reserved3[8];
    const PlayerVitals *vitals;
} PlayerObject;

extern uint8_t playerOnFireFlag __asm__("D_801223DC");
extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *, int32_t *, int32_t *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjVehPostNearby(const PlayerObject *player, int32_t *position, uint32_t range)
{
    Position origin = *player->position;
    int32_t distance;

    EGSGeometry_GetFuzzyXZDistancePoint2Point(position, origin.axes, &distance);
    if ((uint32_t)distance < range && player->vitals->health > 0 && !playerOnFireFlag)
        SysPostMessage(12, 4, 666, player->id, 0, 0, 0, 0);
}

/* SF3 unit: obj_veh_update_hazard | SF3ObjVehUpdateHazard */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_2668 in
 * src/recovered/bnr_obj_veh.c at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

extern void ParticleFireMove(int16_t index, int32_t *position);
extern void ParticleFireFade(int16_t index);
extern void SF3ObjVehUpdateFire(uint8_t *gobj, int32_t mode, uint8_t flag);
extern void SF3ObjVehPostNearby(uint8_t *player, int32_t *point, uint32_t range);
extern void SysSoundGetSongVolPan(int32_t bank, int32_t song, uint8_t *gobj,
                                 int16_t *volume, int16_t *pan);
extern void SysSoundPlaySongVolPan(int32_t bank, int32_t song,
                                  int16_t volume, int16_t pan);
extern uint8_t gNotKilledByMovingObject, gMultiPlayerFlag;
extern uint8_t *gPlayerInfo, *gPlayer2Info;

void SF3ObjVehUpdateHazard(uint8_t *gobj, uint32_t range, int32_t extra)
{
    int32_t position[3];
    int16_t volume, pan;
    int32_t *source;
    register uint32_t savedRange __asm__("$17") = range;
    register int32_t scale __asm__("$17");
    register uint8_t *info __asm__("$3");
    register int32_t kind __asm__("$3");
    register int32_t *where __asm__("$5");
    register int32_t soundVolume __asm__("$2");

    (void)extra;
    source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    kind = gobj[38];
    where = position;
    if (kind == 7)
        ParticleFireMove(*(int16_t *)(gobj + 2), where);
    else if (kind == 17)
        SF3ObjVehUpdateFire(gobj, 0, 1);
    if (gNotKilledByMovingObject) {
        SF3ObjVehPostNearby(gPlayerInfo, position, savedRange);
        if (gMultiPlayerFlag)
            SF3ObjVehPostNearby(gPlayer2Info, position, savedRange);
    }
    info = *(uint8_t **)(gobj + 12);
    if (*(uint32_t *)(info + 0x154) & 2) {
        scale = *(int32_t *)(info + 0x24);
        kind = gobj[38];
        if (kind == 7)
            ParticleFireFade(*(int16_t *)(gobj + 2));
        SysSoundGetSongVolPan(0, 20, gobj, &volume, &pan);
        soundVolume = volume;
        scale >>= 9;
        volume = soundVolume * scale >> 7;
        SysSoundPlaySongVolPan(0, 20, volume, pan);
    }
}

/* SF3 unit: obj_veh_finish_movement | SF3ObjVehFinishMovement */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_27D8 in
 * src/recovered/bnr_obj_veh.c at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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

extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern int32_t movementGobjIsStopMovingAndRotating(uint8_t *object);
extern void ObjectMedFireSndStop(uint8_t *object);
extern void MovementRemoveGobj(uint8_t *object);
extern void SF3ObjVehUpdateHazard(uint8_t *object, uint32_t range, int32_t extra);
extern void SF3ObjVehStartFireSound(uint8_t *object);
extern void SF3ObjVehStopFireSound(uint8_t *object);
extern void SF3ObjVehStartLinkedFire(uint8_t *object, int32_t flags);

void SF3ObjVehFinishMovement(uint8_t *object, int32_t flags, uint8_t *done,
                             uint32_t range, int32_t extra)
{
    SF3ObjVehUpdateHazard(object, range, extra);
    if ((uint8_t)movementGobjIsStopMovingAndRotating(object)) {
        if (object[38] == 7) {
            int32_t fire = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 72);
            if (fire != -1) {
                uint8_t *flame = gGobjArray[fire];
                flame[0] &= ~0x40;
                ObjectMedFireSndStop(flame);
            }
        } else if (object[38] == 17) {
            SF3ObjVehStopFireSound(object);
        }
        if (object[0] & 0x40) {
            if (object[38] != 7)
                SF3ObjVehStartFireSound(object);
            else
                SF3ObjVehStartLinkedFire(object, flags);
        }
        MovementRemoveGobj(object);
        object[0] &= ~8;
        object[36] |= 0x80;
        *done = 1;
    }
}

