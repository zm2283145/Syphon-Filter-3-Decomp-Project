#include "sf3/recovered.h"

extern int32_t EGSMath_VectorModulus(int32_t *vector, int32_t *length);

static inline void scalePlaneNormal(int32_t factor, int32_t *dot,
                                    const int32_t *normal, int32_t *scaled)
{
    int32_t x = normal[0];

    *dot = factor;
    scaled[0] = EGSMathFIXMul(x, factor);
    scaled[1] = EGSMathFIXMul(normal[1], *dot);
    scaled[2] = EGSMathFIXMul(normal[2], *dot);
}

/* Project onto the plane and restore the input length. The zero projection
 * has no direction, so return 1 and leave a zero vector in output. */
int32_t EGSGeometry_VectorAlignAlongPlane(int32_t *vector, const int32_t *normal,
                                         int32_t *output)
{
    int32_t direction[4];
    int32_t scaled[4];
    int32_t dot;
    int32_t length;
    int32_t factor = EGSMathFIXMul(vector[0], normal[0])
                   + EGSMathFIXMul(vector[1], normal[1])
                   + EGSMathFIXMul(vector[2], normal[2]);

    scalePlaneNormal(factor, &dot, normal, scaled);
    direction[0] = vector[0] - scaled[0];
    direction[1] = vector[1] - scaled[1];
    direction[2] = vector[2] - scaled[2];

    if (direction[0] == 0 && direction[1] == 0 && direction[2] == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
        return 1;
    }

    GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
    EGSMath_VectorModulus(vector, &length);
    output[0] = EGSMathFIXMul(direction[0], length);
    output[1] = EGSMathFIXMul(direction[1], length);
    output[2] = EGSMathFIXMul(direction[2], length);
    return 0;
}
