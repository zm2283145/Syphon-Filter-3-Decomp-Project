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
extern void SF3ObjVehSpawnLinkedFire(const struct VehicleSpawnObject *);

void SF3ObjVehUpdateHealthTier(uint8_t *vehicle, int32_t unusedKind)
{
    register VehicleObject *object __asm__("$7") = (VehicleObject *)vehicle;
    register const VehicleHealth *health __asm__("$5");
    register uint32_t maxBits __asm__("$3");
    register int32_t maximum __asm__("$2");
    register int32_t oneThird __asm__("$3");
    register int32_t twoThirds __asm__("$2");
    register int32_t tier __asm__("$4");
    int32_t current;
    uint32_t state;

    __asm__ volatile ("" : "=r"(object) : "0"(object) : "$31", "memory");
    health = object->health;
    maxBits = (uint32_t)health->maximum << 16;
    __asm__ ("" : "=r"(maxBits) : "0"(maxBits));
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
            SF3ObjVehSpawnLinkedFire((const struct VehicleSpawnObject *)object);
    }
}
