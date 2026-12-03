#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_init.c, SF2 retail 0x800968DC); names from the SF2 SYPHON.MAP. */

int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t *face, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus((int32_t *)(face + 0x68), &modulus);
    *force = EGSMathFIXMul(*(int32_t *)(face + 0x84), modulus);
    return 1;
}
