#include "sf3/recovered.h"

void ParticleInitLifeColor(uint32_t life, uint32_t color)
{
    uint16_t flags = ((SfCameraFlagsView *)gCameraArray)->flags;
    sf3_particle_life_color_word0 = life;
    if (flags & 0x10) {
        int32_t gray = (int32_t)((color >> 16) & 0xffu) +
                       ((int32_t)(color & 0xff00u) >> 8) +
                       (int32_t)(color & 0xffu);
        sf3_particle_life_color_word1 = (gray >> 2) << 8;
    } else {
        sf3_particle_life_color_word1 = color;
    }
    sf3_particle_life_color_word2 = 0;
    sf3_particle_life_color_word3 = 0;
}
