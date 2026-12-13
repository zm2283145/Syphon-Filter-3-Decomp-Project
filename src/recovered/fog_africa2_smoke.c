#include "sf3/recovered.h"

extern int32_t sf3_fog_africa2_word_b;
extern int32_t sf3_fog_africa2_smoke_direction;
extern struct { uint32_t word; int32_t active; } sf3_fog_africa2_shake;
extern void ParticleSmoke(int32_t id, const int32_t *position,
                          const int32_t *direction, int32_t scale, int32_t flags);
extern void GameCameraShakeStop(uint8_t *shake);

void SF3FOG_Africa2Smoke(const uint8_t *object)
{
    const uint8_t *frame = (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    register const int32_t *coords = (const int32_t *)(uintptr_t)*(const SfAddress *)(frame + 12);
    int32_t position[4];

    position[0] = coords[5];
    position[1] = coords[6];
    sf3_fog_africa2_word_b = 0;
    position[2] = coords[7];
    position[1] = (int32_t)(0u - (uint32_t)position[1]);
    ParticleSmoke(-1, position, &sf3_fog_africa2_smoke_direction, 4096, 0);
    GameCameraShakeStop((uint8_t *)&sf3_fog_africa2_shake);
}
