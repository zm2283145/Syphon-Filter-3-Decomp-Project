/* Localized PAL version of src/recovered/i_draw_crossbow_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDrawCrossbowCursor: SYPHON.MAP name (claude WORKLIST candidate; copilot round 9). Sibling of iDrawGrenadeCursor.
 * Ages the eight trail polys at iface +3276 (24-byte flat primitives, newest four copied from the live markers at
 * iface +5196 with halved colour), then, when the projected point is in front of the camera, sizes the four live
 * 28-byte gradient-line markers from the screen depth against the projection distance (clamped 8..12) and scatters
 * them at random angles around the aim point, tinted red (or green when initWord_80121A80 is set); otherwise parks
 * the markers at (1024,1024). sfDcMax is the inlined max helper retail reproduces (quotient copied into the
 * helper's return value before the compare). */

static inline int32_t sfDcMax(int32_t a, int32_t b)
{
    return a > b ? a : b;
}

void iDrawCrossbowCursor(uint8_t *iface, int32_t *scr, int32_t unused, int32_t size)
{
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col; uint32_t xy0, xy1; } SfDcF;
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col0; uint32_t xy0; uint32_t col1; uint32_t xy1; } SfDcG;
    extern int32_t initWord_80121A80;
    SfDcF *t = (SfDcF *)(iface + (3276 + PAL_HUD_SHIFT));
    SfDcG *p = (SfDcG *)(iface + (5196 + PAL_HUD_SHIFT));
    int32_t i;
    int32_t d;
    int32_t r;
    int32_t a;
    int32_t x;
    int32_t y;
    uint32_t xy;
    int32_t sz;
    uint8_t b;

    for (i = 11; i >= 4; i--) {
        t[i].xy0 = t[i - 4].xy0;
        t[i].xy1 = t[i - 4].xy1;
        t[i].col = ((t[i - 4].col >> 1) & 0x7F7F7F) | 0x40000000;
        t[i].size = t[i - 4].size + 4;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    for (i = 3; i >= 0; i--) {
        t[i].xy0 = p[i].xy0;
        t[i].xy1 = p[i].xy1;
        t[i].size = p[i].size + 4;
        t[i].col = (p[i].col1 & 0xFFFFFF) | 0x40000000;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    if (scr[2] > 0 && *(int32_t *)(iface + 88) >= 0) {
        d = *(uint16_t *)(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 248) + 4);
        if (scr[2] <= d)
            r = 12;
        else if (scr[2] >= d * 2)
            r = 8;
        else {
            r = d * 12 / scr[2];
            r = sfDcMax(r, 8);
        }
        sz = (scr[2] >> 3) + size - 18;
        xy = *(uint16_t *)&scr[0] | (*(uint16_t *)&scr[1] << 16);
        sz = sz < 0 ? 0 : sz;
        for (i = 0; i < 4; i++) {
            a = rand() & 0xFFF;
            x = rcos(a) * r / 16384;
            y = rsin(a) * r / 20480;
            p[i].xy0 = xy;
            p[i].xy1 = (uint16_t)(scr[0] + x) | ((scr[1] + y) << 16);
            a = rand() & 31;
            if (initWord_80121A80 == 0) {
                p[i].col0 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0xE0) | 0x50000000;
                p[i].col1 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0x80);
            } else {
                b = a + 16;
                p[i].col0 = (b << 16) | (((a + 0xE0) & 0xFF) << 8) | b | 0x50000000;
                p[i].col1 = (b << 16) | (((a + 0x80) & 0xFF) << 8) | b;
            }
            p[i].size = sz;
            ((uint8_t *)&p[i].col0)[3] |= 2;
        }
    } else {
        for (i = 0; i < 4; i++) {
            p[i].xy1 = 0x04000400;
            p[i].xy0 = 0x04000400;
        }
    }
}
