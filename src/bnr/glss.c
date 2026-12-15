/* SF3 unit: obj_glss_dispatch | SF3ObjGlssDispatch */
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

/* SF3 unit: obj_glss_show_detail | SF3ObjGlssShowDetail */
#include <stdint.h>

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} GlassModel;

typedef struct {
    uint32_t reserved;
    uint32_t state;
    GlassModel *model;
    uint8_t padding[27];
    uint8_t flags;
} GlassObject;

extern void EGSAnimShowDetailDef(GlassModel *);

void SF3ObjGlssShowDetail(GlassObject *glass, int32_t message)
{
    if (message != 41) {
        GlassModel *model = glass->model;

        if (!(model->flags & 8))
            glass->flags |= 2;
        else
            EGSAnimShowDetailDef(model);
    } else {
        uint32_t state = glass->state & ~0xF00u;
        uint8_t flags = glass->flags;
        glass->state = state | 0x300u;
        glass->flags = flags | 2;
    }
}

/* SF3 unit: obj_glss_impact | SF3ObjGlssImpact */
/* Adapted from SF2 src/recovered/bnr_obj_glss_impact.c, OBJ_GLSS_0534.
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
#include "sf3/script.h"

static inline void position(uint8_t *obj, int32_t *out)
{
    uint8_t *node = *(uint8_t **)(obj + 8);
    uint8_t *frame = *(uint8_t **)(node + 12);
    out[0] = *(int32_t *)(frame + 20);
    out[1] = *(int32_t *)(frame + 24);
    out[2] = *(int32_t *)(frame + 28);
    out[1] = -out[1];
}

/* OBJ_GLSS.BNR +0x534. The glass dispatcher calls this impact check at +0x264. */
void SF3ObjGlssImpact(uint8_t *object, int32_t kind, int32_t source)
{
    extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);
    int32_t glass[4], other[4];
    uint8_t *actor = (uint8_t *)(uintptr_t)gGobjArray[source];

    /* The retail code reads the glass position before the actor position. */
    {
        uint8_t *node = *(uint8_t **)(object + 8);
        uint8_t *frame = *(uint8_t **)(node + 12);
        glass[0] = *(int32_t *)(frame + 20);
        glass[1] = *(int32_t *)(frame + 24);
        glass[2] = *(int32_t *)(frame + 28);
        glass[1] = -glass[1];
    }
    position(actor, other);
    if (kind == 37 || ((kind == 43 || glass[1] < other[1] + 105) &&
        ((iBitArrayTest(3, *(uint32_t **)(actor + 16)) && (*(uint8_t **)(actor + 16))[12] == 1)
         || (*(uint8_t **)(actor + 16))[12] == 8
         || iBitArrayTest(10, *(uint32_t **)(actor + 16))))) {
        DamageGOBJ(-1, (int16_t)source, *(int16_t *)(object + 2),
                   *(int16_t *)(*(uint8_t **)(object + 24) + 8), 16);
    }
}

/* SF3 unit: obj_glss_shatter | SF3ObjGlssShatter */
/* Adapted from SF2 src/recovered/bnr_obj_glss.c, OBJ_GLSS_06BC.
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
} Glass;

extern int32_t gExploDir[];
extern uint8_t gCameraArray[];
extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
extern void ObjectGetTransformedBoundingBox(Glass *, int32_t *);
extern void *ParticleGlassPaneWallShatter(int32_t, Glass *, int32_t *, int32_t *, int32_t *);
extern void SysPlaySong(int32_t, int32_t, Glass *, int32_t);
extern void CobjRemoveWindowGobj(Glass *);
extern void CobjRemoveCollisionBoxGobj(Glass *);
extern void EGSDisplayRemoveDamage(Glass *);
extern void EGSAnimShowDetailDef(uint8_t *);

void SF3ObjGlssShatter(Glass *glass, int32_t shooter)
{
    int32_t bounds[8];

    if (glass->state & 0x40) {
        ObjectGetTransformedBoundingBox(glass, bounds);
        ParticleGlassPaneWallShatter(shooter, glass, bounds, bounds + 4, gExploDir);
        SysPlaySong(0, 45, glass, 0);
        CobjRemoveWindowGobj(glass);
        CobjRemoveCollisionBoxGobj(glass);
    }

    if (!(glass->detail[10] & 8)) {
        glass->flags |= 2;
        EGSDisplayDeleteAnim(gCameraArray, glass->detail);
    } else {
        EGSDisplayRemoveDamage(glass);
        EGSAnimShowDetailDef(glass->detail);
    }
    glass->state |= 1;
}

/* SF3 unit: obj_glss_update_model | SF3ObjGlssUpdateModel */
#include <stdint.h>

typedef struct {
    uint8_t reserved[6];
    int16_t maximum;
    int16_t current;
} GlassDamage;

typedef struct {
    uint8_t reserved[4];
    uint32_t flags;
    uint8_t reserved2[16];
    const GlassDamage *damage;
} GlassObject;

extern void ObjectMultiStateSetModel(GlassObject *, int);

void SF3ObjGlssUpdateModel(GlassObject *glass)
{
    GlassObject *object = glass;
    const GlassDamage *damage;
    int state;
    int maximum, two_thirds, one_third, current;
    unsigned flags;

    damage = object->damage;
    maximum = damage->maximum;
    two_thirds = (2 * maximum) / 3;
    one_third = maximum / 3;
    current = damage->current;

    if (current < one_third)
        state = 2;
    else
        state = current < two_thirds;
    flags = object->flags & 0xF00;
    if (state != (int)(flags >> 8))
        ObjectMultiStateSetModel(object, state);
}

/* SF3 unit: obj_glss_destroy_linked | SF3ObjGlssDestroyLinked */
#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} GlassObject;

typedef struct {
    uint8_t reserved[42];
    uint8_t type;
    uint8_t reserved2[29];
    int16_t linked_id;
    uint8_t reserved3[2];
} GlassRecord;

extern const GlassRecord *gameObjectsInfo;
extern GlassObject **gGobjArray;
extern void DamageGOBJDestroy(void *, void *, int16_t);

void SF3ObjGlssDestroyLinked(uint8_t *glass)
{
    const GlassRecord *records;
    int32_t glass_id;
    const GlassRecord *record;
    int32_t id;

    glass_id = *(int16_t *)(glass + 2);
    records = gameObjectsInfo;
    record = (const GlassRecord *)((uintptr_t)(glass_id * (int32_t)sizeof(*record)) + (uintptr_t)records);
    id = record->linked_id;
    if (id != -1 && records[id].type == 64)
        DamageGOBJDestroy(gGobjArray[id], 0, 18);
}

