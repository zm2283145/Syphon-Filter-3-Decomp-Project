#include "sf3/recovered.h"

void PhysicsGobjDampenRotation(const uint8_t *object, uint32_t coefficient)
{
    register const uint8_t *owner __asm__("$17") = object;
    register uint32_t factor __asm__("$16");
    uint32_t sum[3];
    uint32_t change[3];
    register const uint8_t *first __asm__("$2");
    register const uint8_t *input __asm__("$3");
    register uint8_t *output __asm__("$4");
    first = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[0] = *(const uint32_t *)(first + 0xe0)
        + *(const uint32_t *)(first + 0xf0);
    input = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[1] = *(const uint32_t *)(input + 0xe4)
        + *(const uint32_t *)(input + 0xf4);
    input = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[2] = *(const uint32_t *)(input + 0xe8)
        + *(const uint32_t *)(input + 0xf8);
    factor = 0u - coefficient;
    change[0] = (uint32_t)EGSMathFIXMul((int32_t)sum[0], (int32_t)factor);
    change[1] = (uint32_t)EGSMathFIXMul((int32_t)sum[1], (int32_t)factor);
    change[2] = (uint32_t)EGSMathFIXMul((int32_t)sum[2], (int32_t)factor);
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf0) += change[0];
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf4) += change[1];
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf8) += change[2];
}
