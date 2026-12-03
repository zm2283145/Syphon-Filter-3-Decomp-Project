#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_gobj_commands.c, SF2 retail 0x800AF9F0); names from the SF2 SYPHON.MAP. */

int32_t ssDistGobjToGobj(int16_t first, int16_t second)
{
    extern void ObjectIDGetPosition(int32_t id, int32_t *position);
    int32_t a[4];
    int32_t b[4];
    int32_t distance;
    ObjectIDGetPosition(first, a);
    ObjectIDGetPosition(second, b);
    EGSGeometry_GetFuzzyDistancePoint2Point(a, b, &distance);
    return distance;
}
