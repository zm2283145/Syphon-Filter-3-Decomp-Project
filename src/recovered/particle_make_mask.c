#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_make_mask.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

unsigned int particleMakeMask(int value)
{
    extern int Lzc(int);
    unsigned int mask = 0;
    if (value != 0) {
        if (value < 0)
            value = -value;
        mask = 0x7fffffffU >> Lzc(value);
    }
    return mask;
}
