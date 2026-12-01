#include "sf3/recovered.h"

void ParticleInitDirectionZero(void)
{
    sf3_particle_direction_word0 = 0;
    sf3_particle_direction_word1 = 0;
    sf3_particle_direction_vector[0] = 0;
    sf3_particle_direction_vector[1] = 0;
    sf3_particle_direction_vector[2] = 0;
}
