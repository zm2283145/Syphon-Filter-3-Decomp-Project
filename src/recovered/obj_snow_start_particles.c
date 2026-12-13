#include <stdint.h>

register const uint8_t *module __asm__("$23");

typedef struct {
    uint32_t v[3];
    uint32_t pad;
} Direction;

typedef struct {
    uint8_t reserved[36];
    int16_t fade;
    uint8_t reserved2[18];
    int32_t kind;
} ParticleGroup;

extern uint16_t particleInitRadius;
extern void ParticleInitAngle(uint32_t, uint32_t, uint32_t);
extern void ParticleInitLifeColor(uint32_t, uint32_t);
extern void ParticleInitDirection(const Direction *, int32_t, uint32_t);
extern void *ParticleStart(int32_t, int32_t, int32_t);

ParticleGroup *SF3ObjSnowStartParticles(int32_t count)
{
    register const uint8_t *cursor __asm__("$5");
    register uint16_t radius __asm__("$2");
    Direction direction;
    ParticleGroup *group;

    /* Preserve the native frame save and S7-relative vector copy order. */
    __asm__ volatile ("" : "=r"(count) : "0"(count) : "$31");
    cursor = module;
    __asm__ ("" : "=r"(cursor) : "0"(cursor));
    cursor += 0xE00;
    __asm__ ("" : "=r"(cursor) : "0"(cursor));
    direction.v[0] = ((const Direction *)cursor)->v[0];
    direction.v[1] = ((const Direction *)cursor)->v[1];
    direction.v[2] = ((const Direction *)cursor)->v[2];
    __asm__ volatile ("" : : : "memory");
    direction.pad = ((const volatile Direction *)cursor)->pad;
    __asm__ volatile ("" : : "m"(direction));

    ParticleInitAngle(1365, 1023, 255);
    ParticleInitLifeColor(3, 0);
    ParticleInitDirection(&direction, 0, 0);
    radius = 8;
    __asm__ ("" : "=r"(radius) : "0"(radius));
    particleInitRadius = radius;
    group = ParticleStart(count, 2, 2);
    if (group != 0) {
        group->kind = 5;
        group->fade = -2630;
    }
    return group;
}
