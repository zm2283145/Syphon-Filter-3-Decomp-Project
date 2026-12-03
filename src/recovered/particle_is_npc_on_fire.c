#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_is_npcon_fire.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int ParticleIsNPCOnFire(int id)
{
    extern unsigned char *ParticleFindGroup(int);
    int result = 0;
    unsigned char *group = ParticleFindGroup((short)(id | 0x4000));
    if (group) {
        unsigned int color = *(unsigned int *)(group + 4) & 0xffff00;
        if (color - 1 <= 0xfeff)
            result = 1;
    }
    return result;
}
