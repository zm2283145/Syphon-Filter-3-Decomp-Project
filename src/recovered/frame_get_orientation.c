#include "sf3/recovered.h"

int32_t EGSFrameGetOrientation(const SfFrame *frame, const SfFrame *relative,
                                SfVectorWords12 *orientation)
{
    SfMatrixView32 matrix;
    int32_t result = EGSFrameGetRotationMatrix(frame, relative, &matrix);

    orientation->word[0] = (uint32_t)(int32_t)(int16_t)matrix.rotation[2];
    orientation->word[1] = (uint32_t)(int32_t)(int16_t)matrix.rotation[5];
    orientation->word[2] = (uint32_t)(int32_t)(int16_t)matrix.rotation[8];
    return result;
}
