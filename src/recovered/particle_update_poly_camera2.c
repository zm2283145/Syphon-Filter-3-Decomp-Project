#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_update_poly_camera2.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleUpdatePolyCamera2(unsigned char *particle)
{
    extern char *camera2Particle;
    EGSMiscMemcpy(camera2Particle + particle[0x29] * 96 + 12, particle + 0x38, particle[0x3b] + 1);
}
