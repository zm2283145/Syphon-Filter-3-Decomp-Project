/* SF3 unit: obj_efx_dispatch | SF3ObjEfxDispatch */
#include <stdint.h>

typedef struct {
    uint8_t reserved[20];
    int32_t position[3];
} EffectTransform;

typedef struct {
    uint8_t reserved[12];
    const EffectTransform *transform;
} EffectModel;

typedef struct {
    uint8_t flags, scrollRate;
    int16_t id;
    uint8_t reserved[4];
    const EffectModel *model;
} EffectObject;

extern EffectObject **gGobjArray;
extern const uint8_t *gameObjectsInfo;
extern uint8_t **gPlayerCameraF8;
extern int32_t activeScrollEffects __asm__("sf3_packet_area_word0");
extern void ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
extern void ParticleFireHide(int16_t);
extern void GameCameraSetScrimScrollRate(void *, uint8_t);
extern void InitFunction_06D28(EffectObject *);

void SF3ObjEfxDispatch(const uint8_t *message)
{
    register const uint8_t *packet __asm__("$4") = message;
    register int32_t index __asm__("$2");
    register EffectObject **objects __asm__("$3");
    register EffectObject *object __asm__("$6");
    register void *camera __asm__("$7");
    register int32_t id __asm__("$3");
    register uint32_t type __asm__("$4");
    register int32_t offset __asm__("$2");
    register const uint8_t *base __asm__("$3");
    register const uint8_t *record __asm__("$2");
    register uint32_t kind __asm__("$5");
    register uint32_t show __asm__("$3");
    volatile int32_t position[4];

    __asm__ volatile ("" : "=r"(packet) : "0"(packet) : "$31", "memory");
    index = *(const int32_t *)(packet + 8);
    objects = gGobjArray;
    __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
    object = objects[index];
    camera = gPlayerCameraF8;
    id = object->id;
    __asm__ volatile ("" : "=r"(id), "=r"(packet) : "0"(id), "1"(packet) : "memory");
    type = *(const uint16_t *)packet;
    __asm__ ("" : "=r"(id), "=r"(type), "=r"(camera) : "0"(id), "1"(type), "2"(camera));
    offset = id * 19;
    __asm__ ("" : "=r"(offset) : "0"(offset));
    base = gameObjectsInfo;
    __asm__ ("" : "=r"(base), "=r"(offset) : "0"(base), "1"(offset));
    offset *= 4;
    __asm__ ("" : "=r"(offset) : "0"(offset));
    record = (const uint8_t *)((uint32_t)offset + (uintptr_t)base);
    __asm__ ("" : "=r"(record) : "0"(record));
    show = 5;
    __asm__ volatile ("" : "=r"(show), "=r"(record) : "0"(show), "1"(record) : "memory");
    kind = record[42];

    if (type == show) {
        object->flags |= 0x40;
        if (kind != 78) {
            register const EffectTransform *transform __asm__("$3") = object->model->transform;
            register int32_t x __asm__("$2");
            register int32_t y __asm__("$2");
            register int32_t z __asm__("$3");
            register int32_t *point __asm__("$3");
            register uint32_t tall __asm__("$2");
            __asm__ ("" : "=r"(transform) : "0"(transform));
            x = transform->position[0];
            __asm__ ("" : "=r"(x) : "0"(x));
            position[0] = x;
            __asm__ ("" : : : "memory");
            y = transform->position[1];
            __asm__ ("" : "=r"(y) : "0"(y));
            position[1] = y;
            __asm__ ("" : : : "memory");
            z = transform->position[2];
            __asm__ ("" : "=r"(z) : "0"(z));
            y = -y;
            __asm__ ("" : "=r"(y) : "0"(y));
            position[1] = y;
            __asm__ ("" : : : "memory");
            tall = 79;
            __asm__ ("" : "=r"(tall) : "0"(tall));
            position[2] = z;
            point = (int32_t *)position;
            if (kind == tall) {
                __asm__ ("" : "=r"(point) : "0"(point));
                ParticleFireShow(object->id, point, 3072, 0);
            } else if (kind == 94) {
                register int32_t *argument __asm__("$5") = point;
                __asm__ ("" : "=r"(argument) : "0"(argument));
                ParticleFireShow(object->id, argument, 4096, 1);
            }
        } else {
            if (!activeScrollEffects)
                GameCameraSetScrimScrollRate(camera, object->scrollRate);
            activeScrollEffects++;
        }
    } else if (type == 4) {
        object->flags &= 0xBF;
        if (kind != 78)
            ParticleFireHide(object->id);
        else if (--activeScrollEffects <= 0) {
            GameCameraSetScrimScrollRate(camera, 0);
            activeScrollEffects = 0;
        }
    } else if (type != 9 && type == 2) {
        if (kind == 78)
            activeScrollEffects = 0;
        InitFunction_06D28(object);
    }
}

