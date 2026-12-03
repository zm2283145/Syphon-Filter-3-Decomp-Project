#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_point_project_on_plane.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_PointProjectOnPlane(uint32_t *point, uint32_t *plane, int *out)
{
    int v[3];
    int dist;
    int *p = v;
    EGSGeometry_GetDistancePoint2Plane(point, plane, (void *)&dist);
    p[0] = EGSMathFIXMul(plane[4], dist);
    p[1] = EGSMathFIXMul(plane[5], dist);
    p[2] = EGSMathFIXMul(plane[6], dist);
    out[0] = point[0] - v[0];
    out[1] = point[1] - v[1];
    out[2] = point[2] - v[2];
    return 0;
}
