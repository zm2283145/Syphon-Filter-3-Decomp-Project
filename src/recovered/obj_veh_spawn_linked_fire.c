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
