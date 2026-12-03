#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsmath_int_vector_scale_to_length.c; names from the SF2 SYPHON.MAP. */

int EGSMathINT_VectorScaleToLength(int *in, int length, int *out)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int modulus;
    int m;

    EGSMath_VectorModulus(in, &modulus);
    m = modulus;
    if (m == 0) {
        return 7;
    }
    out[0] = in[0] * length / m;
    out[1] = in[1] * length / m;
    out[2] = in[2] * length / m;
    return 0;
}
