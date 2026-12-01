#include "sf3/recovered.h"

uint32_t EGSMath_MatrixInvert(const SfMatrixView32 *input,
                             SfMatrixView32 *output)
{
    SfVectorWords12 translation;

    TransposeMatrix((const uint8_t *)input, (uint8_t *)output);
    output->translation[0] = input->translation[0];
    output->translation[1] = input->translation[1];
    output->translation[2] = input->translation[2];
    translation.word[0] = input->translation[0];
    translation.word[1] = input->translation[1];
    translation.word[2] = input->translation[2];
    translation.word[0] = 0u - translation.word[0];
    translation.word[1] = 0u - translation.word[1];
    translation.word[2] = 0u - translation.word[2];
    ApplyMatrixLV((const uint8_t *)output, translation.word, translation.word);
    output->translation[0] = translation.word[0];
    output->translation[1] = translation.word[1];
    output->translation[2] = translation.word[2];
    return 0;
}
