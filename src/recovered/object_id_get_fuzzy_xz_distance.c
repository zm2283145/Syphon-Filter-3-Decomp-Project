#include "sf3/recovered.h"

/* SF3-only routine beside the script commands (no SF2 prototype counterpart). Name is a GUESS: fuzzy XZ distance between two object ids via ObjectIDGetPosition and EGSGeometry_GetFuzzyXZDistancePoint2Point. Compiled with gcc-2.7.2-psx. */

int32_t ObjectIDGetFuzzyXZDistance(int32_t id1, int32_t id2)
{
    extern void ObjectIDGetPosition(int16_t id, int32_t *position);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *distance);
    int32_t p1[4];
    int32_t p2[4];
    int32_t distance;
    ObjectIDGetPosition(id1, p1);
    ObjectIDGetPosition(id2, p2);
    EGSGeometry_GetFuzzyXZDistancePoint2Point(p1, p2, &distance);
    return distance;
}