#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_init_emitter_mask.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleInitEmitterMask(int *position, int *mask)
{
    struct vec4 { int w[4]; };
    extern int emitterType;
    extern struct vec4 emitterMask;
    extern int emitterPos1[];
    emitterType = 1;
    emitterMask = *(struct vec4 *)mask;
    emitterPos1[0] = position[0] - (emitterMask.w[0] >> 1);
    emitterPos1[1] = position[1] - (emitterMask.w[1] >> 1);
    emitterPos1[2] = position[2] - (emitterMask.w[2] >> 1);
}
