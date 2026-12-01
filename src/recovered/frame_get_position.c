#include "sf3/recovered.h"

int32_t EGSFrameGetPosition(const SfFrame *frame, const SfFrame *relative,
                            uint32_t *output)
{
    if (relative == frame) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
    } else if (relative == 0) {
        output[0] = ((const SfMatrixView32 *)frame)->translation[0];
        output[1] = ((const SfMatrixView32 *)frame)->translation[1];
        output[2] = ((const SfMatrixView32 *)frame)->translation[2];
    } else if (frame == 0) {
        SfMatrixView32 inverse;

        EGSMath_MatrixInvert((const SfMatrixView32 *)relative, &inverse);
        output[0] = inverse.translation[0];
        output[1] = inverse.translation[1];
        output[2] = inverse.translation[2];
    } else {
        SfMatrixView32 inverse;

        output[0] = ((const SfMatrixView32 *)frame)->translation[0];
        output[1] = ((const SfMatrixView32 *)frame)->translation[1];
        output[2] = ((const SfMatrixView32 *)frame)->translation[2];
        EGSMath_MatrixInvert((const SfMatrixView32 *)relative, &inverse);
        ApplyMatrixLV((const uint8_t *)&inverse, output, output);
        output[0] += inverse.translation[0];
        output[1] += inverse.translation[1];
        output[2] += inverse.translation[2];
    }
    output[1] = 0u - output[1];
    return 0;
}
