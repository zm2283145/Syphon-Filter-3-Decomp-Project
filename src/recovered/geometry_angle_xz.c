#include "sf3/recovered.h"

int32_t ratan2(int32_t y, int32_t x);

int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input,
                                               uint32_t *output)
{
    *output = (uint32_t)ratan2((int32_t)input->word[0],
                               (int32_t)input->word[2]);
    return 0;
}
