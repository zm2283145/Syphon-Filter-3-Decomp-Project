#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_int_vector_to_angle_yx.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometryINT_VectorToAngleYX(int *vector, int *angles)
{
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(int *, int *);
    angles[1] = ratan2(vector[0], vector[2]);
    EGSGeometryINT_VectorGetAngleFromXZPlane(vector, angles);
    angles[2] = 0;
    return 0;
}
