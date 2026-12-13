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
