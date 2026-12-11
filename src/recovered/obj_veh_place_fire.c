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
