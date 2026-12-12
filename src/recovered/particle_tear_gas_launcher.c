#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_tear_gas_launcher.c; names from the SF2 SYPHON.MAP. */

struct SfGlPart;

void ParticleTearGasLauncher(int id, int32_t *point)
{
    extern struct SfGlPart *ParticleGrenadeLauncher(int, int32_t *);
    short *particle = (short *)ParticleGrenadeLauncher(id, point);
    if (particle) {
        particle[0x14] = 0;
        particle[0x0f] = id * 16 + (*(uint32_t *)&gExeTick & 15);
    }
}
