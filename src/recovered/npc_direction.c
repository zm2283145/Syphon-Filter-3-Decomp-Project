#include "sf3/recovered.h"

int32_t npcIsPosInThisDirection(const int32_t *position,
                                const int32_t *direction,
                                const int32_t *origin)
{
    uint32_t delta[3];
    delta[0] = (uint32_t)position[0] - (uint32_t)origin[0];
    delta[1] = (uint32_t)position[1] - (uint32_t)origin[1];
    /* Retain the intermediate Y write before flattening the vector. */
    __asm__ volatile ("" : : "m"(delta[1]) : "memory");
    delta[2] = (uint32_t)position[2] - (uint32_t)origin[2];
    delta[1] = 0;
    GTEMath_VectorNormal(delta, delta);
    return (int32_t)(SF_LINEAR_PRODUCT((int32_t)delta[0], direction[0])
                     + SF_LINEAR_PRODUCT((int32_t)delta[2], direction[2]));
}
