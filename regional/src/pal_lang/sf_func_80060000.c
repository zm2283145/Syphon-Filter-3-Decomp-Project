/* Localized PAL version of src/recovered/sf_func_80060000.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* sf_func_80060000 (SF3 0x80060000, 2,204 bytes): SF3-only interface animation for hide state 7 (between iAnimateBinoculars (6)
 * and iAnimateMenu (8)); no SF1/SF2 counterpart, so the address name is kept (no defensible guess). Written fresh in the
 * style of iAnimateIR: waits for the doodad polys (22 quads at +972, 4 triangles at +1804, 12 quads at +108 of the
 * interface primitive block +3168), on show builds the frame / rotating ring vertices, at level 12 resets the colours, and
 * while level < 12 fades the three grey levels and scales the corner brackets. The poly link word is read before the kind
 * store (retail load/store order). No register variables, asm statements, volatile or extra flags (claude match-main r16). */
#include <stdint.h>

extern int iModifyAnimateFactor(uint8_t, int32_t *);
extern void iDeleteDoodads(uint8_t *);
extern void EGSDisplayAddPoly(uint8_t *, uint8_t *);
extern int rsin(int);
extern int rcos(int);

int32_t sf_func_80060000(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
    uint32_t c2, c4, c12;
    uint8_t *base = iface + (3168 + PAL_HUD_SHIFT);
    uint8_t *p, *poly;
    int32_t i, level, link;

    if (WORD(iface, 64) < 0) {
        for (i = 0; i < 22; ++i) {
            p = base + (972 + i * 32);
            if (WORD(p, 0))
                return WORD(iface, 100) == 7;
        }
        for (i = 0; i < 4; ++i) {
            p = base + (1804 + i * 28);
            if (WORD(p, 0))
                return WORD(iface, 100) == 7;
        }
        for (i = 0; i < 12; ++i) {
            poly = base + (108 + i * 24);
            if (WORD(poly, 0))
                return WORD(iface, 100) == 7;
        }
    }
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 64)))
        return 0;
    level = WORD(iface, 64);
    if (show) {
        if (!level) {
            int32_t left, right, top, bottom, angle, x, y, ox, oy;
            uint8_t *q, *r;
            for (i = 0; i < 22; ++i) {
                p = base + (972 + i * 32);
                link = WORD(p, 0);
                HALF(p, 4) = 2;
                if (!link)
                    EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
            }
            HALF(base, 978) = 2;
            HALF(base, 1106) = 2;
            for (i = 0; i < 4; ++i) {
                p = base + (1804 + i * 28);
                link = WORD(p, 0);
                HALF(p, 4) = 2;
                if (!link)
                    EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
            }
            for (i = 0; i < 12; ++i) {
                poly = base + (108 + i * 24);
                link = WORD(poly, 0);
                HALF(poly, 4) = 2;
                if (!link)
                    EGSDisplayAddPoly(*(uint8_t **)(iface + 28), poly);
            }
            left = WORD(iface, 12) - 50;
            right = WORD(iface, 20) + 50;
            top = WORD(iface, 16) - 50;
            bottom = WORD(iface, 24) + 50;
            WORD(base, 988) = XY(left, top);
            WORD(base, 992) = XY(right, top);
            WORD(base, 996) = XY(left, -70);
            WORD(base, 1000) = XY(right, -70);
            WORD(base, 1020) = XY(left, 70);
            WORD(base, 1024) = XY(right, 70);
            WORD(base, 1028) = XY(left, bottom);
            WORD(base, 1032) = XY(right, bottom);
            WORD(base, 1052) = XY(left, -70);
            WORD(base, 1056) = XY(left, 70);
            WORD(base, 1060) = XY(-120, -70);
            WORD(base, 1064) = XY(-120, 70);
            WORD(base, 1084) = XY(120, -70);
            WORD(base, 1088) = XY(120, 70);
            WORD(base, 1092) = XY(right, -70);
            WORD(base, 1096) = XY(right, 70);
            WORD(base, 1820) = XY(120, 70);
            WORD(base, 1824) = XY(114, 70);
            WORD(base, 1828) = XY(120, 65);
            WORD(base, 1848) = XY(-120, 70);
            WORD(base, 1852) = XY(-114, 70);
            WORD(base, 1856) = XY(-120, 65);
            WORD(base, 1876) = XY(120, -70);
            WORD(base, 1880) = XY(114, -70);
            WORD(base, 1884) = XY(120, -65);
            WORD(base, 1904) = XY(-120, -70);
            WORD(base, 1908) = XY(-114, -70);
            WORD(base, 1912) = XY(-120, -65);
            x = 0;
            ox = 0;
            y = 10;
            oy = 20;
            q = base + 1100;
            r = base + 1292;
            for (i = 0, angle = 1024; i < 7; ++i, angle -= 341) {
                if (i) {
                    int32_t sine = rsin(angle);
                    int32_t cosine = rcos(angle);
                    x = cosine * 12 / 4096;
                    ox = cosine * 24 / 4096;
                    y = sine * 10 / 4096;
                    oy = sine * 20 / 4096;
                    if (i & 1) {
                        WORD(q, 24) = XY(x, -y);
                        WORD(q, 56) = XY(-x, y);
                    } else {
                        WORD(q, 16) = XY(x, -y);
                        WORD(q, 48) = XY(-x, y);
                        q += 64;
                    }
                    WORD(r, 24) = XY(x, -y);
                    WORD(r, 28) = XY(ox, -oy);
                    WORD(r, 56) = XY(-x, y);
                    WORD(r, 60) = XY(-ox, oy);
                    r += 64;
                }
                if (i < 6) {
                    if (!(i & 1)) {
                        WORD(q, 28) = XY(x, -y);
                        WORD(q, 20) = 0;
                        WORD(q, 52) = 0;
                        WORD(q, 60) = XY(-x, y);
                    }
                    WORD(r, 16) = XY(x, -y);
                    WORD(r, 20) = XY(ox, -oy);
                    WORD(r, 48) = XY(-x, y);
                    WORD(r, 52) = XY(-ox, oy);
                }
            }
        } else if (level == 12) {
            for (i = 0; i < 4; ++i) {
                p = base + (972 + i * 32);
                WORD(p, 12) = 0x28000000;
            }
            for (i = 0; i < 4; ++i) {
                p = base + (1804 + i * 28);
                WORD(p, 12) = 0x20000000;
            }
        }
    } else if (level < 0) {
        iDeleteDoodads(iface);
        return 0;
    }
    if (level < 12) {
        c12 = level * 255 / 12;
        c12 = ((uint8_t)c12 << 16) | ((uint8_t)c12 << 8) | (uint8_t)c12 | 0x28000000;
        c2 = level * 2;
        c2 = ((uint8_t)c2 << 16) | ((uint8_t)c2 << 8) | (uint8_t)c2 | 0x28000000;
        c4 = level * 4;
        c4 = ((uint8_t)c4 << 16) | ((uint8_t)c4 << 8) | (uint8_t)c4 | 0x28000000;
        for (i = 0; i < 22; ++i) {
            p = base + (972 + i * 32);
            if (i >= 10) {
                if (i & 1)
                    WORD(p, 12) = c4;
                else
                    WORD(p, 12) = c2;
            } else if (i >= 4) {
                if (i & 1)
                    WORD(p, 12) = c2;
                else
                    WORD(p, 12) = c4;
            } else
                WORD(p, 12) = c12;
            p[15] |= 2;
        }
        c12 = (c12 & 0xffffff) | 0x20000000;
        for (i = 0; i < 4; ++i) {
            p = base + (1804 + i * 28);
            WORD(p, 12) = c12;
            p[15] |= 2;
        }
        c2 = (c2 & 0xffffff) | 0x40000000;
        for (i = 0; i < 12; ++i) {
            poly = base + (108 + i * 24);
            WORD(poly, 12) = c2;
            poly[15] |= 2;
        }
        for (i = 0; i < 4; ++i) {
            int32_t x1 = 60, y1 = 65, x2 = 114, y2 = 35, x3 = 108, y3 = 60;
            if (i & 1) {
                x1 = -60;
                x2 = -114;
                x3 = -108;
            }
            x1 = x1 * level / 12;
            x2 = x2 * level / 12;
            x3 = x3 * level / 12;
            if (i & 2) {
                y1 = -65;
                y2 = -35;
                y3 = -60;
            }
            y1 = y1 * level / 12;
            y2 = y2 * level / 12;
            y3 = y3 * level / 12;
            poly = base + (108 + i * 72);
            WORD(poly, 16) = XY(x1, y1);
            WORD(poly, 40) = WORD(poly, 20) = XY(x3, y1);
            WORD(poly, 64) = WORD(poly, 44) = XY(x2, y3);
            WORD(poly, 68) = XY(x2, y2);
        }
    }
    return 1;
#undef HALF
#undef WORD
#undef XY
}
