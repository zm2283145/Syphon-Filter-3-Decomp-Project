#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_taser_set_target.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleTaserSetTarget(int unused, int bone)
{
    extern char taserTargetBone;
    if (bone < 0)
        taserTargetBone = 0;
    else
        taserTargetBone = bone;
}
