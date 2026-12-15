/* Localized PAL version of src/recovered/i_animate_letterbox.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iAnimateLetterbox 0x80062740 (960 bytes): SF2 prototype SYPHON.MAP name. Fresh C from the SF3
 * disassembly (copilot round 9). Slides the two letterbox bars in or out and emits their polys.
 * Keys: sfLbAdd is a static inline packed 16-bit pair add; the busy flag is uint8_t; SfLbPoly
 * models the bar primitive. Field names are guesses. */
static inline int32_t sfLbAdd(int32_t a, int32_t b)
{
    ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
    ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
    return a;
}

typedef struct SfLbPoly { int32_t link; int16_t f4, f6; int32_t tag; int32_t code; int32_t xy0, xy1, xy2, xy3; } SfLbPoly;
int32_t iAnimateLetterbox(uint8_t *obj, uint8_t arg1)
{
    extern int32_t sfFactor(int32_t, int32_t *) __asm__("iModifyAnimateFactor");
    extern void sfAddPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayAddPoly");
    extern void sfDelPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayDeletePoly");
    uint8_t *base;
    uint8_t *p;
    SfLbPoly *q;
    int32_t i;
    int32_t level;
    int32_t mode;
    int32_t h;

    base = obj + (0xC60 + PAL_HUD_SHIFT);
    mode = *(int32_t *)(obj + 0x64);
    if (mode == 12) {
        return 0;
    }
    if (*(int32_t *)(obj + 0x50) < 0) {
        uint8_t busy = mode == 11;
        for (i = 0; i < 16; i++) {
            if (*(int32_t *)(base + i * 0x20 + 0x3CC) != 0) {
                return busy;
            }
        }
        if (*(int32_t *)(obj + 0x28) > 0) {
            return busy;
        }
    }
    if (*(int32_t *)(obj + 0x54) >= 10) {
        level = *(int32_t *)(obj + 0x50);
        if (arg1 != 0) {
            if (level < 11) {
                *(int32_t *)(obj + 0x50) = 11;
            }
        } else if (level > 0) {
            *(int32_t *)(obj + 0x50) = 0;
        }
    }
    if ((uint8_t)sfFactor(arg1, (int32_t *)(obj + 0x50)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x50);
    if (arg1 != 0) {
        if (*(int32_t *)(base + 0x3CC) == 0) {
            int32_t x0, y0, x1, y1;
            int32_t c00, c10, c01, c11;
            x0 = *(int32_t *)(obj + 0xC) - 22;
            y0 = *(int32_t *)(obj + 0x10) - 18;
            x1 = *(int32_t *)(obj + 0x14) + 22;
            y1 = *(int32_t *)(obj + 0x18) + 18;
            c00 = (x0 & 0xFFFF) | (y0 << 16);
            c10 = (x1 & 0xFFFF) | (y0 << 16);
            c01 = (x0 & 0xFFFF) | (y1 << 16);
            c11 = (x1 & 0xFFFF) | (y1 << 16);
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 4) = 0;
                *(int32_t *)(p + 0x10) = c00;
                *(int32_t *)(p + 0x14) = c10;
                *(int32_t *)(p + 0x18) = c01;
                *(int32_t *)(p + 0x1C) = c11;
                *(int32_t *)(p + 0xC) = 0x28202020;
                *(int16_t *)(p + 6) = 2;
                *(uint8_t *)(p + 0xF) |= 2;
                sfAddPoly(*(uint8_t **)(obj + 0x1C), p);
            }
        }
        if (level == 12) {
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int32_t *)(p + 0xC) = 0x28000000;
                *(uint8_t *)(p + 0xF) &= ~2;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            p = base + 0x3CC + i * 0x20;
            *(int32_t *)(p + 0xC) = 0x28202020;
            *(uint8_t *)(p + 0xF) |= 2;
        }
        if (level < 0) {
            for (i = 0; i < 16; i++) {
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 6) = 4;
                if (*(int32_t *)p != 0) {
                    sfDelPoly(*(uint8_t **)(obj + 0x1C), p);
                }
            }
            return 0;
        }
    }
    h = 50;
    q = (SfLbPoly *)(base + 0x3CC);
    for (i = 0; i < 8; i++) {
        h = h * level / 12;
        q->xy2 = sfLbAdd(q->xy0, h << 16);
        q->xy3 = sfLbAdd(q->xy1, h << 16);
        q++;
        q->xy0 = sfLbAdd(q->xy2, -h << 16);
        q->xy1 = sfLbAdd(q->xy3, -h << 16);
        q++;
    }
    return 1;
}
