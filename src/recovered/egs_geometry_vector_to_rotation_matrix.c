#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_vector_to_rotation_matrix.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_VectorToRotationMatrix(const uint32_t *vector, int *matrix, int flags)
{
    extern void EGSGeometry_UnitVectorToRotationMatrix(uint32_t *, int *, int);
    uint32_t unit[4];
    GTEMath_VectorNormal(vector, unit);
    EGSGeometry_UnitVectorToRotationMatrix(unit, matrix, flags);
    return 1;
}
