#include "sf3/recovered.h"

/* SF2 SYPHON.MAP names this routine. Scan the animation stream for a frame
 * and save its cursor and number on the display animation. */
int32_t EGSDisplayHASetCurrentFrame(uint8_t *display, int32_t id, uint32_t frame)
{
    uint8_t *ha = (uint8_t *)EGSDisplayGetHA(display, id);
    uint8_t *model = *(uint8_t **)(*(uint8_t **)(display + 16) + 32);
    uint8_t *p;

    if (ha == 0)
        return 45;
    p = *(uint8_t **)(ha + 12);
    for (;;) {
        uint32_t f;
        uint32_t mask;
        int32_t i;
        uint8_t c;

        if ((p[0] >> 4) != 15)
            return 0;
        f = p[1];
        if (f == frame) {
            *(uint8_t **)(ha + 16) = p;
            *(uint32_t *)(ha + 20) = f;
            return 0;
        }
        p += 2;
        if (f == 252)
            return 46;
        {
            const volatile uint8_t *bytes = p;
            uint32_t high = bytes[0];
            uint32_t low = bytes[1];
            mask = low | (high << 8);
        }
        p += 2;
        for (i = 0; i < *(int32_t *)(model + 4); i++) {
            c = p[0];
            if (mask & 1) {
                if (!(c & 0x80))
                    p += 2;
                else if (c & 0x40)
                    p += 4;
                else if (!(c & 0x20))
                    p += 3;
                else
                    p += 6;
                if (f == 1 || i == 0)
                    p += 3;
            }
            mask >>= 1;
        }
    }
}
