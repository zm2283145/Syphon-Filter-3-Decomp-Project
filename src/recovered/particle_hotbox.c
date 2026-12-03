#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_hotbox.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleHotbox(int *box, int flag)
{
    struct vec4 { int w[4]; };
    extern unsigned char particleHotboxFlag;
    extern struct vec4 particleHotboxPos;
    extern int particleHotboxDepth;
    extern int particleHotboxWidth;
    particleHotboxFlag = flag;
    if (flag) {
        particleHotboxPos = *(struct vec4 *)(box + 1);
        if (box[13] > box[15]) {
            particleHotboxDepth = box[13];
            particleHotboxWidth = box[15];
        } else {
            particleHotboxDepth = box[15];
            particleHotboxWidth = box[13];
        }
    }
}

