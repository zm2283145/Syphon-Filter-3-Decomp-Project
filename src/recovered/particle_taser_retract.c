#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_taser_retract.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleTaserRetract(void)
{
    extern short particleTaserState;
    extern uint32_t mPointSrcLights[];
    if (particleTaserState != 3) {
        particleTaserState = 3;
        if (mPointSrcLights[1])
            EGSDisplayPointSourceOff(&mPointSrcLights[1]);
    }
}
