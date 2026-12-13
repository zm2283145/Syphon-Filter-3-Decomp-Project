#include <stdint.h>

extern int32_t sf3SnowParticleGroup;
extern uint8_t sf3SnowActive;
extern void ParticleGroupFree(int32_t);

void SF3ObjSnowReleaseGroup(void)
{
    int32_t group = sf3SnowParticleGroup;

    sf3SnowActive = 0;
    if (group != 0) {
        ParticleGroupFree(group);
        sf3SnowParticleGroup = 0;
    }
}
