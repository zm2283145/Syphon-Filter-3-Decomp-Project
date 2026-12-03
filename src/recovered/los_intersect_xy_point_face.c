#include "sf3/recovered.h"

/* iLOSGeometry_GetIntersectXYPoint2Face: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x8009A670); symbols relocated to SF3 addresses. */

uint8_t iLOSGeometry_GetIntersectXYPoint2Face(int32_t *point, uint8_t *face, int32_t tolerance, int32_t *out)
{
    typedef struct SfLosV4 { int32_t x, y, z, w; } SfLosV4;
    extern void LOSVectorNormal(SfLosV4 *in, SfLosV4 *out);
    extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongZ(int32_t *point, uint8_t *face, int32_t *out);
    int32_t side = *(int32_t *)(face + 0x4c);
    int32_t count = *(int32_t *)face;
    SfLosV4 *verts = (SfLosV4 *)(face + 4);
    SfLosV4 n;
    SfLosV4 d;
    int32_t i, j, dot;
    SfLosV4 *a, *b;

    if (side == 0)
        goto fail;
    {
        i = 0;
        if (i < count) {
            a = verts;
            do {
                j = i + 1;
                if (j == count)
                    j = 0;
                b = (SfLosV4 *)(j * 16 + (uintptr_t)verts);
                n.x = a->y - b->y;
                n.y = b->x - a->x;
                n.z = 0;
                LOSVectorNormal(&n, &n);
                d.x = point[0] - a->x;
                d.y = point[1] - a->y;
                dot = d.x * n.x + d.y * n.y;
                if (side < 0 && dot > tolerance)
                    return 0;
                if (side > 0 && dot < -tolerance) {
fail:
                    return 0;
                }
                i++;
                a++;
            } while (i < count);
        }
        out[0] = point[0];
        out[1] = point[1];
        return EGSGeometryINT_PointProjectOnFacePlaneAlongZ(point, face, out + 2);
    }
}
