#include "sf3/recovered.h"

int32_t EGSFrameRotateLocalYXZ(SfFrame *frame, const void *rotation)
{
    return EGSFrameRotateYXZ(frame, frame, rotation);
}
