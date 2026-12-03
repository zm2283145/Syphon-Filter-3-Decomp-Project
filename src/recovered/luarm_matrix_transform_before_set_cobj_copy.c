#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_matrix_copies.c, SF2 retail 0x8009CF34); names from the SF2 SYPHON.MAP. */

/* Static duplicate of SYPHON.MAP LUARM_MATRIX_TRANSFORM_BEFORE_SET (header copy compiled into the collision code); suffix authored. */
void LUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}
