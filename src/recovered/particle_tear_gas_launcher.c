#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_tear_gas_launcher.c; names from the SF2 SYPHON.MAP. */

void ParticleTearGasLauncher(int id)
{
    extern short *ParticleGrenadeLauncher(int);
    short *particle = ParticleGrenadeLauncher(id);
    if (particle) {
        particle[0x14] = 0;
        particle[0x0f] = id * 16 + (*(uint32_t *)&gExeTick & 15);
    }
}
