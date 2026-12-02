#include "sf3/recovered.h"

SfOffset4 *ApplyTransposeMatrixLV(uint32_t *matrix, SfOffset4 *input,
                                  SfOffset4 *output);

int32_t EGSGeometry_ReverseTransformVector(SfOffset4 *input,
                                            uint32_t *matrix,
                                            SfOffset4 *output)
{
    ApplyTransposeMatrixLV(matrix, input, output);
    return 0;
}
