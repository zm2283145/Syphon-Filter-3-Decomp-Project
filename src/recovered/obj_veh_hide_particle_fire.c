#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

extern const uint8_t *gameObjectsInfo;
extern void ParticleFireHide(int32_t);

void SF3ObjVehHideParticleFire(const VehicleObject *vehicle)
{
    struct { uint32_t words[2]; } frame_pad;
    register int32_t id __asm__("$3");
    register int32_t fire_id __asm__("$4");
    const uint8_t *record;

    /* Preserve the retail frame and register schedule without emitting code. */
    __asm__ volatile ("" : "=m"(frame_pad) : : "memory");
    id = vehicle->id;
    __asm__ ("" : "=r"(id) : "0"(id));
    fire_id = id;
    __asm__ ("" : "=r"(fire_id) : "0"(fire_id));
    record = (const uint8_t *)((uintptr_t)(id * 76) + (uintptr_t)gameObjectsInfo);
    if (*(const int16_t *)(record + 72) != -1)
        ParticleFireHide(fire_id & 0xFFF);
}
