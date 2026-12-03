#include "sf3/recovered.h"

void NPCSoundGobj(uint32_t sound, uint32_t gobj, uint32_t position, uint32_t range);
void ParticleHitWall(uint32_t position, uint32_t normal, uint32_t type, uint32_t color);

void iDamageShowParticleGlassSpark(uint32_t gobj, uint32_t position, uint32_t normal, uint32_t type)
{
    NPCSoundGobj(1, gobj, normal, 480);
    ParticleHitWall(position, normal, type, 0x00c0ffff);
}
