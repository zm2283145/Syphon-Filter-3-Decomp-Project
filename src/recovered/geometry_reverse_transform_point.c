#include "sf3/recovered.h"

extern void sf3_reverse_transform_point(void *point);

int32_t EGSGeometry_ReverseTransformPoint(void *point)
{
    sf3_reverse_transform_point(point);
    return 0;
}
