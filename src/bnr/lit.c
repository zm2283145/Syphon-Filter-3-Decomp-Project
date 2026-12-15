/* SF3 unit: obj_lit_dispatch | SF3ObjLitDispatch */
#include "sf3/recovered.h"

void SF3ObjLitDispatch(uint8_t *packet)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define TARGET(obj) (*(int16_t **)((obj) + 24))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern int32_t SF3ObjLitAllowsPrimaryMode(int32_t);
    extern int32_t SF3ObjLitAllowsSecondaryMode(int32_t);
    extern void SF3ObjLitCycle(uint8_t *, SfAddress, int32_t);
    extern void SF3ObjLitUpdateLinked(uint8_t *, int32_t);
    extern void SF3ObjLitUpdateFlare(uint8_t *, SfAddress, int32_t, uint32_t);
    extern void LIGHTObjInit(uint8_t *, int32_t);
    extern void CobjAddWindowGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveWindowGobj(uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectBlinkingLightUpdateForShow(uint8_t *);
    extern void ObjectSetLightState(uint8_t *, int32_t);
    extern void ObjectStartAmbientSoundCheck(int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void ObjectStopAmbientSoundCheck(int32_t, int32_t, int32_t);
    extern void ObjectBeamCheckAndDestroy(uint8_t *);
    extern void DamageDestroyImmediately(uint32_t, int32_t);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void ObjectGlassForceShatter(int32_t, uint8_t *, int32_t, int32_t, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern uint8_t *gPlayerInfo;
    register uint8_t *msg __asm__("$18") = packet;
    register uint8_t *obj __asm__("$16");
    register int32_t kind __asm__("$17");
    register SfAddress model __asm__("$19");
    register int32_t sound __asm__("$20");
    register uint32_t first __asm__("$4");
    register int32_t hideMessage __asm__("$21");
    register uint32_t message __asm__("$3");
    register SfAddress *objects __asm__("$3");
    register int32_t index __asm__("$2");
    register uint8_t *record __asm__("$2");
    register uint8_t *anim __asm__("$3");

    __asm__ ("" : "=r"(msg) : "0"(msg));
    index = *(int32_t *)(msg + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    obj = (uint8_t *)(uintptr_t)objects[index];
    __asm__ volatile ("" : "=r"(obj) : "0"(obj) : "memory");
    {
        register int32_t id __asm__("$3");
        register int32_t offset __asm__("$2");
        register uint8_t *base __asm__("$3");
        id = OBJECT_ID(obj);
        __asm__ ("" : "=r"(id) : "0"(id));
        first = 9;
        __asm__ ("" : "=r"(id), "=r"(first) : "0"(id), "1"(first));
        offset = id * 19;
        __asm__ ("" : "=r"(offset) : "0"(offset) : "memory");
        base = gameObjectsInfo;
        __asm__ ("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base));
        record = (uint8_t *)((uint32_t)(4 * offset) + (uintptr_t)base);
    }
    __asm__ ("" : "=r"(record) : "0"(record) : "memory");
    anim = ANIM(obj);
    kind = record[42];
    __asm__ ("" : "=r"(anim), "=r"(kind) : "0"(anim), "1"(kind));
    model = *(SfAddress *)(anim + 12);
    message = *(volatile uint16_t *)msg;
    sound = *(int16_t *)(record + 74);
    __asm__ ("" : "=r"(model), "=r"(message), "=r"(sound) : "0"(model), "1"(message), "2"(sound));

    if (message == first) {
        if (obj[0] & 0x20)
            SF3ObjLitCycle(obj, model, kind);
    } else if (message == 5) {
        uint32_t flags;
        if (kind == 63 || (uint32_t)(kind - 98) < 2 || kind == 56 || kind == 54 || kind == 57) {
            register int32_t id __asm__("$3");
            register int32_t offset __asm__("$2");
            register uint8_t *base __asm__("$3");
            register int32_t parameter __asm__("$3");
            id = OBJECT_ID(obj);
            __asm__ ("" : "=r"(id) : "0"(id));
            offset = id * 19;
            __asm__ ("" : "=r"(offset) : "0"(offset) : "memory");
            base = gameObjectsInfo;
            __asm__ ("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base));
            parameter = *(int16_t *)(base + 4 * offset + 74);
            __asm__ ("" : "=r"(parameter) : "0"(parameter));
            if (parameter == 32)
                ANIM(obj)[10] |= 0x10;
        }
        flags = obj[0];
        if (flags & 0x40)
            return;
        if (!(flags & 0x10))
            goto disableImmediately;
        obj[0] = flags | 0x40;
        if ((uint8_t)SF3ObjLitAllowsPrimaryMode(kind)) {
            if ((uint8_t)SF3ObjLitAllowsSecondaryMode(kind))
                CobjAddWindowGobj(obj, 1, 0, 0);
            else
                CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        }
        flags = obj[0];
        if (flags & 0x20) {
            register uint32_t lit __asm__("$2");
            ObjectBlinkingLightUpdateForShow(obj);
            flags = obj[0];
            lit = flags & 1;
            __asm__ ("" : "=r"(lit) : "0"(lit));
            if (lit && (flags & 0x40) && TARGET(obj)[4] > 0)
                obj[36] |= 0x40;
        } else if (flags & 2) {
            goto flareOn;
        } else {
            ObjectSetLightState(obj, 1);
        }
        if (obj[0] & 2) {
flareOn:
            SF3ObjLitUpdateFlare(obj, model, kind, 1);
            ObjectStartAmbientSoundCheck(kind, sound, 1, (int32_t)(uintptr_t)obj, 0);
        }
        if (kind == 128)
            SF3ObjLitUpdateLinked(obj, obj[0] & 2);
        return;
disableImmediately:
        DamageDestroyImmediately(-1, OBJECT_ID(obj));
    } else {
        hideMessage = 4;
        __asm__ ("" : "=r"(hideMessage) : "0"(hideMessage));
        if (message == hideMessage) {
            uint32_t flags = obj[0];
            if (!(flags & 0x40))
                return;
            obj[0] = flags & 0xbf;
            if (flags & 2) {
                SF3ObjLitUpdateFlare(obj, model, kind, 0);
                ObjectStopAmbientSoundCheck(kind, sound, 1);
            }
            {
                register uint32_t lit __asm__("$2");
                flags = obj[0];
                lit = flags & 0x20;
                __asm__ ("" : "=r"(lit) : "0"(lit));
                if (lit) {
                    lit = flags & 1;
                    __asm__ ("" : "=r"(lit) : "0"(lit));
                    if (lit && (flags & 0x40) && TARGET(obj)[4] > 0)
                        obj[36] &= ~0x40;
                }
            }
            if ((uint8_t)SF3ObjLitAllowsPrimaryMode(kind)) {
                if ((uint8_t)SF3ObjLitAllowsSecondaryMode(kind))
                    CobjRemoveWindowGobj(obj);
                else
                    CobjRemoveBulletCollisionBoxGobj(obj);
            }
        } else if (message == 12) {
            uint32_t flags;
            uint8_t *anim;
            if (TARGET(obj)[4] > 0)
                return;
            ObjectBeamCheckAndDestroy(obj);
            flags = obj[0];
            obj[0] = flags & 0xef;
            if (flags & 2) {
                ObjectSetLightState(obj, 0);
                if (kind == 128)
                    SF3ObjLitUpdateLinked(obj, 0);
                if (obj[0] & 0x40) {
                    SF3ObjLitUpdateFlare(obj, model, kind, 0);
                    ObjectStopAmbientSoundCheck(kind, sound, 1);
                    if (TARGET(obj)[1] == hideMessage)
                        ObjectElectronicDestruction(obj, *(int32_t *)(msg + 4));
                }
            }
            if ((uint8_t)SF3ObjLitAllowsSecondaryMode(kind)) {
                if (obj[0] & 0x20) {
                    obj[0] &= ~1;
                    obj[36] &= ~0x40;
                }
                obj[39] |= 2;
                return;
            }
            if (obj[0] & 0x40) {
                int32_t type = TARGET(obj)[1];
                register int32_t amount __asm__("$6");
                if ((uint32_t)(type - 5) >= 2 && type != 10) {
                    volatile int32_t position[4];
                    register int32_t *frame __asm__("$3");
                    register int32_t y __asm__("$2");
                    register int32_t z __asm__("$3");
                    register int32_t *point __asm__("$7");
                    amount = 10;
                    __asm__ ("" : "=r"(amount) : "0"(amount));
                    frame = *(int32_t **)(ANIM(obj) + 12);
                    __asm__ volatile ("" : "=r"(frame) : "0"(frame) : "memory");
                    position[0] = frame[5];
                    y = frame[6];
                    __asm__ volatile ("" : "=r"(y) : "0"(y) : "memory");
                    point = (int32_t *)position;
                    __asm__ ("" : "=r"(point) : "0"(point));
                    position[1] = y;
                    z = frame[7];
                    __asm__ ("" : "=r"(z) : "0"(z));
                    position[1] = -y;
                    *(int32_t *)&position[2] = z;
                    if (kind != 59)
                        amount = 5;
                    ObjectGlassForceShatter(*(int32_t *)(msg + 4), obj, amount,
                                            (int32_t)(uintptr_t)point, (int32_t)(uintptr_t)point);
                }
            }
            anim = ANIM(obj);
            if (!(anim[10] & 8))
                return;
            EGSAnimShowDetailDef(anim);
            if (obj[0] & 0x40)
                EGSDisplayRemoveDamage(obj);
            *(uint32_t *)(*(uint8_t **)(ANIM(obj) + 16) + 40) &= ~0x100000u;
        } else if (message - 18 < 2) {
            if (TARGET(obj)[4] > 0) {
                if (!(uint8_t)SF3ObjLitAllowsPrimaryMode(kind))
                    TARGET(obj)[4] = 1;
                if (obj[0] & 0x20)
                    obj[0] &= ~1;
                obj[1] |= 0x80;
                DamageDestroyImmediately(OBJECT_ID(gPlayerInfo), OBJECT_ID(obj));
            } else {
                if ((uint8_t)SF3ObjLitAllowsPrimaryMode(kind))
                    TARGET(obj)[4] = TARGET(obj)[3];
                else
                    TARGET(obj)[4] = 32767;
                if (obj[0] & 0x20)
                    obj[0] |= 1;
                obj[1] &= ~0x80;
                ObjectSetLightState(obj, 1);
            }
            goto updateLinked;
        } else if (message == 39) {
            if (TARGET(obj)[4] > 0) {
                register uint32_t flags __asm__("$4");
                **(int16_t **)(msg + 16) = ((obj[0] >> 4) ^ 1) & 1;
                flags = obj[0];
                __asm__ ("" : "=r"(flags) : "0"(flags));
                if (flags & 0x20) {
                    register uint32_t lit __asm__("$2") = flags & 1;
                    register uint32_t *out __asm__("$3");
                    __asm__ ("" : "=r"(lit) : "0"(lit) : "memory");
                    out = *(uint32_t **)(msg + 12);
                    *out = lit;
                }
            }
        } else if (message == 40) {
            if (TARGET(obj)[4] > 0) {
                if (**(int16_t **)(msg + 16))
                    obj[0] &= ~0x10;
                if (obj[0] & 0x20) {
                    if (**(int32_t **)(msg + 12)) {
                        obj[0] |= 1;
                    } else {
                        uint8_t *anim = ANIM(obj);
                        if (anim[10] & 8)
                            EGSAnimShowDetailDef(anim);
                    }
                }
            } else {
                obj[1] |= 0x80;
                obj[0] &= ~0x10;
            }
updateLinked:
            if (kind == 128)
                SF3ObjLitUpdateLinked(obj, TARGET(obj)[4] > 0);
        } else if (message == 2) {
            LIGHTObjInit(obj, kind);
        }
    }
#undef OBJECT_ID
#undef TARGET
#undef ANIM
}

/* SF3 unit: obj_lit_mode | SF3ObjLitAllowsPrimaryMode SF3ObjLitAllowsSecondaryMode */
#include <stdint.h>

int32_t SF3ObjLitAllowsPrimaryMode(int32_t mode)
{
    int32_t allowed = 0;

    if (mode != 99 && mode != 57)
        allowed = mode != 62;
    return allowed;
}

int32_t SF3ObjLitAllowsSecondaryMode(int32_t mode)
{
    int32_t allowed = 0;

    if ((uint32_t)mode - 59u >= 2u)
        allowed = mode != 53;
    return allowed;
}

/* SF3 unit: obj_lit_cycle | SF3ObjLitCycle */
#include <stdint.h>
#include "sf3/scratchpad.h"

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} LightAnim;

typedef struct {
    uint8_t reserved[8];
    int16_t health;
} LightState;

typedef struct {
    uint8_t flags;
    uint8_t controls;
    int16_t id;
    uint8_t reserved1[4];
    LightAnim *anim;
    uint8_t reserved2[12];
    LightState *state;
} LightObject;

extern uint8_t *gameObjectsInfo;
extern void ObjectSetLightState(uint8_t *, int32_t);
extern void EGSAnimShowDetailDef(char *);
extern void EGSAnimHideDetailDef(char *);
extern void SF3ObjLitUpdateFlare(uint8_t *, uint32_t, int32_t, uint32_t);
extern void SF3ObjLitUpdateLinked(const LightObject *, int32_t);

void SF3ObjLitCycle(LightObject *object, uint32_t model, int32_t kind)
{
    register uint32_t flags __asm__("$3") = object->flags;
    register uint32_t controls __asm__("$2");
    register uint32_t remaining __asm__("$3");
    register int32_t id __asm__("$3");
    register LightAnim *anim __asm__("$4");

    if (!(flags & 0x40))
        return;
    __asm__ ("" : "=r"(flags) : "0"(flags));
    controls = flags & 1;
    __asm__ ("" : "=r"(controls) : "0"(controls));
    if (!controls || object->state->health <= 0)
        return;
    controls = object->controls;
    remaining = (controls & 0x7F) - 1;
    controls &= 0x80;
    __asm__ ("" : "=r"(controls), "=r"(remaining) : "0"(controls), "1"(remaining));
    controls |= remaining & 0x7F;
    object->controls = controls;
    __asm__ ("" : "=r"(controls) : "0"(controls), "m"(object->controls));
    if (controls & 0x7F)
        return;

    ObjectSetLightState((uint8_t *)object, ((object->flags >> 1) ^ 1) & 1);
    controls = object->flags;
    id = object->id;
    anim = object->anim;
    __asm__ ("" : "=r"(controls), "=r"(id), "=r"(anim) : "0"(controls), "1"(id), "2"(anim));
    object->flags = controls | 0x10;
    __asm__ ("" : "=r"(id) : "0"(id), "m"(object->flags));
    object->controls = (object->controls & 0x80) | (gameObjectsInfo[76 * id + 0x4A] & 0x7F);
    if (anim->flags & 8) {
        if (!(object->flags & 2))
            EGSAnimShowDetailDef((char *)anim);
        else
            EGSAnimHideDetailDef((char *)anim);
    }

    SF_SCRATCHPAD_CALL(SF3ObjLitUpdateFlare((uint8_t *)object, model, kind,
                                          (object->flags >> 1) & 1));
    if (kind == 128)
        SF3ObjLitUpdateLinked(object, object->flags & 2);
}

/* SF3 unit: obj_lit_update_linked | SF3ObjLitUpdateLinked */
#include <stdint.h>

typedef struct {
    uint8_t reserved[9];
    uint8_t state;
    uint8_t padding[14];
    uint32_t timer;
} LightModel;

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
    uint32_t padding;
    LightModel *model;
    uint8_t reserved2[26];
    uint8_t kind;
} LightObject;

typedef struct {
    uint8_t reserved[48];
    int32_t next;
    uint8_t padding[20];
    int16_t first;
    uint16_t reserved2;
} LightRecord;

extern const LightRecord *gameObjectsInfo;
extern LightObject *const *gGobjArray;

void SF3ObjLitUpdateLinked(const LightObject *object, int32_t enabled)
{
    int32_t scale;
    const LightRecord *records;
    int32_t id;
    int32_t end;
    uint32_t light_type;
    uint32_t lit;
    uint32_t unlit;

    /* Split the 76-byte stride around the retail pointer load. */
    scale = object->id * 19;
    records = gameObjectsInfo;
    id = ((const LightRecord *)((uintptr_t)records + 4 * (uintptr_t)scale))->first;
    if (id == -1)
        return;
    light_type = 8;
    lit = 23;
    unlit = 64;
    end = -1;
    do {
        LightObject *linked = gGobjArray[id];

        if (!linked)
            return;
        if (linked->kind == light_type && !(linked->flags & 0x20))
            return;
        if (enabled) {
            ((volatile LightObject *)linked)->model->timer = 0;
            ((volatile LightObject *)linked)->model->state = lit;
        } else {
            linked->model->state = unlit;
        }
        id = gameObjectsInfo[id].next;
    } while (id != end);
}

/* SF3 unit: obj_lit_flare | SF3ObjLitUpdateFlare */
#include <stdint.h>

extern void MultiPlayerLensFlare(uint32_t, uint8_t, uint16_t, int32_t, int32_t);

void SF3ObjLitUpdateFlare(uint8_t *object, uint32_t model, int32_t kind, uint32_t mode)
{
    uint32_t flags;
    uint32_t size;

    flags = object[0] & 0x80;
    if (flags)
        size = 8192;
    else if (kind == 98)
        size = 8192;
    else
        size = kind == 63 ? 778 : 0;
    if ((uint16_t)size != 0)
        MultiPlayerLensFlare(model, (uint8_t)mode, (uint16_t)size, 0, 0);
}

