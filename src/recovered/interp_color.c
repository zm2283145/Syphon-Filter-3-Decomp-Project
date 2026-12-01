#include "sf3/recovered.h"

uint32_t iInterpColor(uint32_t from_color, uint32_t to_color,
                      int32_t duration, int32_t phase)
{
    register const uint8_t *left __asm__("$5") = (const uint8_t *)&from_color;
    register uint8_t *right __asm__("$4") = (uint8_t *)&to_color;
    const uint8_t *end;
    uint32_t inverse;
    if (duration < phase) {
        int32_t quotient = phase / duration;
        register int32_t remainder __asm__("$3") = phase % duration;
        __asm__("" : "=r"(remainder) : "0"(remainder), "r"(quotient));
        phase = remainder;
        if (quotient & 1) {
            phase = (uint32_t)duration - (uint32_t)phase;
        }
    }
    inverse = (uint32_t)duration - (uint32_t)phase;
    end = right + 3;
    do {
        register int32_t channel __asm__("$2") = *left;
        register int32_t first __asm__("$3") =
            (int32_t)SF_LINEAR_PRODUCT((int32_t)inverse, channel);
        register int32_t second __asm__("$11");
        register int32_t mixed __asm__("$2");
        __asm__("" : "=r"(first) : "0"(first));
        channel = *right;
        second = (int32_t)SF_LINEAR_PRODUCT(phase, channel);
        __asm__("" : "=r"(second) : "0"(second));
        mixed = (uint32_t)first + (uint32_t)second;
        *right++ = mixed / duration;
        ++left;
    } while ((int32_t)(uintptr_t)right < (int32_t)(uintptr_t)end);
    return to_color;
}
