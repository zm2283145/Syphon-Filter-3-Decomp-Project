#include "sf3/recovered.h"

/* Adapted from the SF2 project's MIT-licensed matching C. */
void iTextAnimateStringOff(uint8_t *node)
{
    register uint8_t *cursor __asm__("$7") = node;
    while (cursor) {
        int32_t count = *(uint16_t *)(cursor + 0x0c);
        register uint8_t *data __asm__("$3") =
            (uint8_t *)(uintptr_t)*(SfAddress *)cursor;
        if (count > 0) {
            register uint8_t *sprite __asm__("$5") = data + 6;
            do {
                --count;
                sprite[-2] -= sprite[-2] >> 2;
                sprite[-1] -= sprite[-1] >> 2;
                sprite[0] -= sprite[0] >> 2;
                sprite += 16;
            } while (count > 0);
        }
        cursor = (uint8_t *)(uintptr_t)*(SfAddress *)(cursor + 0x18);
    }
}
