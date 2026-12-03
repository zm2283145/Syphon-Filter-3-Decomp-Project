#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_init.c, SF2 retail 0x80096930); names from the SF2 SYPHON.MAP. */

int32_t iCollisionPhysicsGetKineticFrictionForce(int32_t *velocity, int32_t friction, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus(velocity, &modulus);
    if (friction < modulus) {
        force[0] = EGSMathFIXMul(velocity[0], -friction);
        force[1] = EGSMathFIXMul(velocity[1], -friction);
        force[2] = EGSMathFIXMul(velocity[2], -friction);
        force[0] = EGSMathFIXDiv(force[0], modulus);
        force[1] = EGSMathFIXDiv(force[1], modulus);
        force[2] = EGSMathFIXDiv(force[2], modulus);
    } else {
        force[0] = -velocity[0];
        force[1] = -velocity[1];
        force[2] = -velocity[2];
    }
    return 1;
}
