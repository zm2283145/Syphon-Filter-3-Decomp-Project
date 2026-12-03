#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_fog_end.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int iFogEnd(int value)
{
    int lo = value & 0xffff;
    int shift = (value >> 16) - 1;
    if (value == 0)
        return 8192;
    return lo + ((4096 - lo) >> shift);
}
