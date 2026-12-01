#include "sf3/recovered.h"

void ParticleInitAngle(uint32_t first, uint32_t second, uint32_t third)
{
    sf3_particle_angle.half_00 = (uint16_t)first;
    sf3_particle_angle.half_02 = (uint16_t)second;
    sf3_particle_angle.word_04 = third;
}
