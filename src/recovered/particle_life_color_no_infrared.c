#include "sf3/recovered.h"

void ParticleInitLifeColorNoInfrared(uint32_t life, uint32_t color)
{
    sf3_particle_life_color_word0 = life;
    sf3_particle_life_color_word1 = color;
    sf3_particle_life_color_word2 = 0;
    sf3_particle_life_color_word3 = 0;
}
