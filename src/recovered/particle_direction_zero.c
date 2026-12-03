#include "sf3/recovered.h"

typedef struct SfParticleVector3 {
    uint32_t word[3];
} SfParticleVector3;

/* sf3_particle_direction_vector is particleInitVel in the SF2 SYPHON.MAP. */
#define PARTICLE_SRA(value,bits) ((uint32_t)((int32_t)(value)>>(bits)))

void ParticleInitDirectionZero(void)
{
    sf3_particle_direction_word0 = 0;
    sf3_particle_direction_word1 = 0;
    sf3_particle_direction_vector[0] = 0;
    sf3_particle_direction_vector[1] = 0;
    sf3_particle_direction_vector[2] = 0;
}

void ParticleInitDirection(const SfParticleVector3 *direction, int32_t spread, uint32_t mode)
{
    uint32_t z, result;
    sf3_particle_direction_vector[0] = direction->word[0] - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[1] = direction->word[1] - PARTICLE_SRA(spread, 1);
    z = direction->word[2];
    sf3_particle_direction_word0 = PARTICLE_SRA(spread, 8);
    sf3_particle_direction_word1 = mode;
    result = z - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[2] = result;
}

void ParticleInitNegativeDirection(const SfParticleVector3 *direction, int32_t spread, uint32_t mode)
{
    uint32_t z, result;
    sf3_particle_direction_vector[0] = (0u - direction->word[0]) - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[1] = (0u - direction->word[1]) - PARTICLE_SRA(spread, 1);
    z = direction->word[2];
    sf3_particle_direction_word0 = PARTICLE_SRA(spread, 8);
    sf3_particle_direction_word1 = mode;
    result = (0u - z) - PARTICLE_SRA(spread, 1);
    sf3_particle_direction_vector[2] = result;
}
