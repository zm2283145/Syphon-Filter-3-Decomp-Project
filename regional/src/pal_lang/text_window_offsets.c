/* Localized PAL version of src/recovered/text_window_offsets.c. Address notes below refer to that source. */
#include "sf3/recovered.h"

void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x,
                           uint16_t *y)
{
    const uint8_t *node =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(window + 0x14);
    register int32_t width __asm__("$3") = 0;
    register int32_t offset __asm__("$7");
    register int32_t result __asm__("$3");
    register uint32_t inset __asm__("$2");

    while (node) {
        const uint8_t *glyph =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)node;
        width += glyph[0x13];
        node = (const uint8_t *)(uintptr_t)*(const SfAddress *)(node + 8);
    }
    /* Keep the byte load unsigned until the explicit sign extension,
     * and finish the subtraction before reading the window flags. */
    inset = window[7];
    __asm__ volatile ("" : "+r" (inset));
    offset = width * 8 - (int8_t)inset;
    __asm__ volatile ("" : "+r" (offset) : : "memory");
    result = offset;
    if (*(const uint32_t *)window & 0x20) {
        result = -offset;
    }
    *y = result + *(const uint16_t *)(window + 0x0a);
    *x = *(const uint16_t *)(window + 8);
}
