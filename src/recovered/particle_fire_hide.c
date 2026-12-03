#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_fire_hide.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleFireHide(short id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup(id);
    if (group)
        ParticleGroupFree(group);
}
