#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_int_get_xzdistance_point2_point.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometryINT_GetXZDistancePoint2Point(int *a, int *b, int *distance)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int delta[4];
    delta[0] = a[0] - b[0];
    delta[1] = a[1] - b[1];
    delta[2] = a[2] - b[2];
    delta[1] = 0;
    EGSMath_VectorModulus(delta, distance);
    return 0;
}
