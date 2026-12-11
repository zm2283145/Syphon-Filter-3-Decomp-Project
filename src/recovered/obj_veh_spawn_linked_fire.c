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

extern const uint8_t *gameObjectsInfo;
extern VehicleObject **gGobjArray;
extern int16_t sf_level_index_8012E2C4;
extern void ParticleFireShow(int16_t id, int32_t *position, int32_t size, int32_t type);

void SF3ObjVehSpawnLinkedFire(const VehicleObject *vehicle)
{
    register const VehicleObject *object __asm__("$7") = vehicle;
    register int32_t id __asm__("$3");
    register int32_t offset __asm__("$2");
    register const uint8_t *info __asm__("$3");
    register const uint8_t *record __asm__("$5");
    int32_t linked;
    volatile int32_t position[4];
    volatile int32_t modelOffset[4];
    register int32_t size __asm__("$6");
    register const VehicleTransform *transform __asm__("$2");
    register int32_t x __asm__("$8");
    register int32_t y __asm__("$3");
    register int32_t negY __asm__("$5");
    register int32_t z __asm__("$9");
    register int32_t kind __asm__("$4");
    register int32_t level __asm__("$3");
    register int32_t requiredLevel __asm__("$2");

    __asm__ volatile("" : "=r"(object) : "0"(object), "m"(position[0]) : "$31", "memory");
    id = object->id;
    __asm__ volatile("" : "=r"(id) : "0"(id));
    offset = id * 19;
    __asm__("" : "=r"(offset) : "0"(offset) : "memory");
    info = gameObjectsInfo;
    __asm__("" : "=r"(offset), "=r"(info) : "0"(offset), "1"(info));
    record = (const uint8_t *)((uint32_t)(offset * 4) + (uintptr_t)info);
    linked = *(const int16_t *)(record + 72);
    if (linked == -1)
        return;
    transform = ((const volatile VehicleModel *)
        ((const volatile VehicleObject *)((VehicleObject *volatile *)gGobjArray)[linked])->model)->transform;
    kind = *(const volatile uint8_t *)(record + 42);
    x = transform->position[0];
    __asm__("" : "=r"(x), "=r"(kind) : "0"(x), "1"(kind));
    position[0] = x;
    __asm__("" : : : "memory");
    y = *(const volatile int32_t *)&transform->position[1];
    __asm__ volatile("" : "=r"(y) : "0"(y) : "memory");
    size = 1228;
    __asm__ volatile("" : "=r"(size) : "0"(size), "r"(y));
    negY = -y;
    __asm__("" : "=r"(negY) : "0"(negY));
    position[1] = y;
    __asm__("" : : : "memory");
    z = transform->position[2];
    level = sf_level_index_8012E2C4;
    __asm__("" : "=r"(level), "=r"(z) : "0"(level), "1"(z));
    requiredLevel = 10;
    __asm__("" : "=r"(requiredLevel) : "0"(requiredLevel));
    position[1] = negY;
    ((int32_t *)position)[2] = z;
    if (level == requiredLevel) {
        register int32_t armoredKind __asm__("$2") = 96;
        register const uint8_t *frame __asm__("$4");
        register uint32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register uint32_t third __asm__("$4");
        register int32_t signedFirst __asm__("$2");
        register int32_t scaledFirst __asm__("$3");
        register int32_t xAdjusted __asm__("$3");
        register int32_t yAdjusted __asm__("$2");
        register int32_t zAdjusted __asm__("$4");

        __asm__ volatile("" : : "r"(requiredLevel));
        __asm__ volatile("" : "=r"(armoredKind) : "0"(armoredKind) : "memory");
        if (kind != armoredKind)
            goto show;
        frame = (const uint8_t *)object->model->transform;
        __asm__ volatile("" : "=r"(frame) : "0"(frame) : "memory");
        first = *(const uint16_t *)(frame + 4);
        __asm__ volatile("" : "=r"(first) : "0"(first) : "memory");
        size = 4096;
        __asm__ volatile("" : "=r"(size) : "0"(size), "r"(first));
        first <<= 16;
        __asm__("" : "=r"(first) : "0"(first));
        signedFirst = (int32_t)first >> 16;
        __asm__("" : "=r"(signedFirst) : "0"(signedFirst));
        scaledFirst = (int32_t)first >> 20;
        __asm__("" : "=r"(scaledFirst), "=r"(signedFirst) : "0"(scaledFirst), "1"(signedFirst));
        modelOffset[0] = signedFirst;
        __asm__("" : : : "memory");
        second = *(const int16_t *)(frame + 10);
        __asm__("" : "=r"(scaledFirst), "=r"(second) : "0"(scaledFirst), "1"(second));
        xAdjusted = x + scaledFirst;
        __asm__("" : "=r"(xAdjusted), "=r"(second) : "0"(xAdjusted), "1"(second));
        modelOffset[1] = second;
        __asm__("" : : : "memory");
        third = *(const uint16_t *)(frame + 16);
        __asm__("" : "=r"(third) : "0"(third));
        second = -second;
        modelOffset[1] = second;
        yAdjusted = negY + (second >> 4);
        position[0] = xAdjusted;
        position[1] = yAdjusted;
        __asm__("" : : : "memory");
        third <<= 16;
        __asm__("" : "=r"(third) : "0"(third));
        modelOffset[2] = (int32_t)third >> 16;
        zAdjusted = z + ((int32_t)third >> 20);
        position[2] = zAdjusted;
    }
show:
    {
        register uint32_t objectId __asm__("$4") = (uint16_t)object->id;
        register int32_t *positionArg __asm__("$5");
        register int32_t type __asm__("$7");
        __asm__ volatile("" : "=r"(objectId) : "0"(objectId) : "memory");
        positionArg = (int32_t *)position;
        __asm__("" : "=r"(positionArg) : "0"(positionArg), "r"(objectId));
        type = 0;
        __asm__("" : "=r"(type) : "0"(type), "r"(positionArg));
        ParticleFireShow(objectId & 0xFFF, positionArg, size, type);
    }
}
