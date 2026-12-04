#include "sf3/recovered.h"

/* EGSMath_RotationMatrixOrthonormalizeYXZ: SF2 SYPHON.MAP name by position (324 bytes in both games). Re-orthonormalises
 * a rotation matrix (MATRIX layout, int16 3x3) keeping the Y column: normalises column 1, rebuilds column 2 as
 * column0 x column1 (normalised) and column 0 as column1 x column2, and writes the result to 'out'. Returns 0. */
int32_t EGSMath_RotationMatrixOrthonormalizeYXZ(int16_t *m, int16_t *out)
{
    extern void OuterProduct12(int32_t *a, int32_t *b, int32_t *r);
    int32_t c0[4];
    int32_t c1[4];
    int32_t c2[4];

    c0[0] = m[0];
    c0[1] = m[3];
    c0[2] = m[6];
    c1[0] = m[1];
    c1[1] = m[4];
    c1[2] = m[7];
    c2[0] = m[2];
    c2[1] = m[5];
    c2[2] = m[8];
    GTEMath_VectorNormal((uint32_t *)c1, (uint32_t *)c1);
    OuterProduct12(c0, c1, c2);
    GTEMath_VectorNormal((uint32_t *)c2, (uint32_t *)c2);
    OuterProduct12(c1, c2, c0);
    out[0] = c0[0];
    out[3] = c0[1];
    out[6] = c0[2];
    out[1] = c1[0];
    out[4] = c1[1];
    out[7] = c1[2];
    out[2] = c2[0];
    out[5] = c2[1];
    out[8] = c2[2];
#ifdef SF_PS1_MATCHING
    /* Retail finishes writing the matrix before clearing the return register. */
    __asm__("" ::: "memory", "$2");
#endif
    return 0;
}