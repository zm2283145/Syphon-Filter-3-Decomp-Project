#include "sf3/recovered.h"

void iTranslateString(uint8_t *node, int32_t dx, int32_t dy)
{
    /* Retail reserves eight stack bytes; the original local is unknown. */
    volatile uint8_t frame[8];
    /* Register bindings reproduce observed allocation, not source names. */
    register uint8_t *cursor __asm__("$8") = node;
    while (cursor) {
        int32_t count = *(const uint16_t *)(cursor + 0x0c);
        int32_t i = 0;
        if (count > 0) {
            do {
                register uint32_t offset __asm__("$4") = (uint32_t)i << 4;
                {
                    register uint8_t *sprite __asm__("$3") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 8) += dx;
                }
                {
                    register uint8_t *sprite __asm__("$4") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 10) += dy;
                }
                ++i;
            } while (i < *(const uint16_t *)(cursor + 0x0c));
        }
        cursor = (uint8_t *)(uintptr_t)
                 *(const SfAddress *)(cursor + 0x18);
    }
}
