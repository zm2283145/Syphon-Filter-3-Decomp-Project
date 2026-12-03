#include "sf3/recovered.h"

typedef struct SfParticlePoint16 {
    int32_t word[4];
} SfParticlePoint16;

extern uint32_t emitterType;
extern SfParticlePoint16 emitterPos1;

void ParticleInitEmitterPoint(const SfParticlePoint16 *point)
{
    emitterType = 0;
    emitterPos1 = *point;
}