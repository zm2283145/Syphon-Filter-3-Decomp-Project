#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_fire_get_radius.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int ParticleFireGetRadius(short id)
{
    extern unsigned char *ParticleFindGroup(int);
    int radius = 0;
    unsigned char *group = ParticleFindGroup(id);
    if (group) {
        unsigned int color = *(unsigned int *)(group + 4) & 0xffff00;
        if (color - 1 <= 0xfeff || group[0x32] == 2)
            radius = group[0x2b] * 2;
    }
    return radius;
}
