#include "sf3/recovered.h"

SfAddress BulletTextureGet(uint32_t type);
void EGSDisplayRegisterDamage(uint32_t a, uint32_t b, uint32_t c, SfAddress texture, uint32_t flags);

void DamageShowTerrainBulletHole(uint32_t a, uint32_t b, uint32_t c, uint32_t type)
{
    SfAddress texture = BulletTextureGet(type);

    if (texture != 0) {
        EGSDisplayRegisterDamage(a, b, c, texture, 0);
    }
}
