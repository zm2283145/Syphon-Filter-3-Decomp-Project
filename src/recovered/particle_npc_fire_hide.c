#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_npcfire_hide.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleNPCFireHide(int id)
{
    extern int ParticleFindGroup(int);
    extern void ParticleGroupFree(int);
    int group = ParticleFindGroup((short)(id | 0x4000));
    if (group)
        ParticleGroupFree(group);
}
