#include "sf3/recovered.h"

typedef struct SfShadowMatrixWords {
    uint32_t word[4];
} SfShadowMatrixWords;

void ShadowCalculateProjectionMatrixTranslation(const uint8_t *shadow,
                                                 uint8_t *projection)
{
    SfShadowMatrixWords matrix = *(const SfShadowMatrixWords *)(uintptr_t)
                                 *(const SfAddress *)(shadow + 0x0c);
    matrix.word[1] = *(const int16_t *)(uintptr_t)
                     (*(const SfAddress *)(shadow + 0x0c) + 0x106);
    *(uint32_t *)(projection + 0x14) = matrix.word[0];
    *(uint32_t *)(projection + 0x18) = matrix.word[1];
    *(uint32_t *)(projection + 0x1c) = matrix.word[2];
}
