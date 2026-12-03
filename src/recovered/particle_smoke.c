#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_smoke.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleSmoke(int a, int b, int unused, int d)
{
    extern void ParticleFire(int, int, int, int, int, int, int);
    ParticleFire(a, b, d, -1, 0, 0, 8);
}
