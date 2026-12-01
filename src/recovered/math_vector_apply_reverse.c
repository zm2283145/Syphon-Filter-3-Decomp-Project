#include "sf3/recovered.h"

uint32_t EGSMath_VectorApplyReverseMatrix(const uint32_t *vector,
                                          const SfMatrixView32 *matrix,
                                          uint32_t *output)
{
    SfMatrixView32 inverse;

    EGSMath_MatrixInvert(matrix, &inverse);
    ApplyMatrixLV((const uint8_t *)&inverse, vector, output);
    output[0] += inverse.translation[0];
    output[1] += inverse.translation[1];
    output[2] += inverse.translation[2];
    return 0;
}
