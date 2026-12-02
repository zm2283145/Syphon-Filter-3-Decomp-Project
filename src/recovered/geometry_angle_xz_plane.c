#include "sf3/recovered.h"

int32_t ratan2(int32_t y, int32_t x);
int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input, int32_t *output);

int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input,
                                                  uint32_t *output)
{
    int32_t horizontal;
    EGSMathFIX_VectorGetXZComponent(input, &horizontal);
    *output = 0u - (uint32_t)ratan2((int32_t)input->word[1], horizontal);
    return 0;
}
