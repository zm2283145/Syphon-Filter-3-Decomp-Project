#include "sf3/recovered.h"

int32_t SquareRoot0(int32_t value);

int32_t iCollisionINTVectorModulus(int32_t *vector)
{
    return SquareRoot0(vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2]);
}
