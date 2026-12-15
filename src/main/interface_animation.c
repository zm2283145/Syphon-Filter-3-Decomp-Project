/* SF3 unit: modify_animate_factor | iModifyAnimateFactor */
#include <stdint.h>
#include <stddef.h>

/* Name from the SF2 prototype SYPHON.MAP. */
int iModifyAnimateFactor(unsigned char increase, int *factor)
{
    if (increase) {
        if (*factor >= 12)
            return 0;
        *factor += 1;
    } else {
        if (*factor < 0)
            return 0;
        *factor -= 1;
    }
    return 1;
}
/* SF3 unit: i_animate_regular | iAnimateRegular */
#include <stdint.h>

/* iAnimateRegular (SF3 US 0x8005EDBC, 1884 bytes): per-tick zoom step of the regular (non-scope) target interface -
 * radar on/off, the four status lines (iCreateLines at +3180), the two corner boxes (+2320, 32-byte records), the
 * bracket triangle (+2384) and the five bracket lines (+2420, 24-byte line records) offset from the packed centre at
 * +744, then the weapon bar lines and iInterfaceWeaponPlace / iInterfaceCountdownPlace. Port of SF2 matcher C's exact
 * iAnimateRegular (SF2 0x8005D748, SYPHON.MAP name), itself shaped after SF1's matched twin func_8004146C. SF3 differs
 * only in interface offsets (+4 from +80 on), the deletable-state mask (8065) and the countdown argument.
 * Struct and field names are local guesses. */

extern uint8_t gMultiPlayerFlag;
extern int iModifyAnimateFactor(uint8_t show, int32_t *factor);
extern void iDeleteTargetCursor(uint8_t *iface);
extern void iInterfaceRadarActivate(uint8_t *iface);
extern void iInterfaceRadarDeactivate(uint8_t *iface);
extern void InterfaceWeaponSelect(uint8_t *iface, int32_t a, int32_t b);
extern uint8_t *iCreateLines(uint8_t *lines, int count, uint32_t color, int flag, uint8_t *display);
extern void EGSDisplayDeletePoly(int32_t display, uint8_t *poly);
extern void iInterfaceWeaponPlace(uint8_t *iface);
extern void iInterfaceCountdownPlace(uint8_t *iface, uint8_t *countdown);

typedef struct SfRgBox { int32_t link; int32_t unk04; uint32_t tag; uint32_t color; uint32_t xy[4]; } SfRgBox;
typedef struct SfRgTri { int32_t link; int32_t unk04; uint32_t tag; uint32_t rgb0; uint32_t xy0; uint32_t rgb1; uint32_t xy1; uint32_t rgb2; uint32_t xy2; } SfRgTri;
typedef struct SfRgLine { int32_t link; int32_t unk04; uint32_t tag; uint32_t color; uint32_t xy0, xy1; } SfRgLine;

#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define UWORD(p, n) (*(uint32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
/* FORCED: halfword adds through (int16_t *)&a / &b - address-taking only to put the packed words in memory (arithmetic and union forms not exact) */
static inline uint32_t AddXY(uint32_t a, uint32_t b)
{
    ((int16_t *)&a)[0] += ((int16_t *)&b)[0];
    ((int16_t *)&a)[1] += ((int16_t *)&b)[1];
    return a;
}

int32_t iAnimateRegular(uint8_t *iface, uint8_t show)
{
    uint32_t center;
    int32_t step, w, h, length, n;
    uint8_t *lines;
    SfRgBox *box;
    SfRgTri *tri;
    SfRgLine *line;

    /* FORCED: see the four FORCED notes below (goto delete loop, staged step-0 temporaries, w/h reused per stage, t/mask clamp) */
    if (!((8065 >> WORD(iface, 100)) & 1) && !show) {
        iDeleteTargetCursor(iface);
        show = 1;
    }
    if (WORD(iface, 40) < 0 && (WORD(iface, 84) > 0 || WORD(iface, 80) > 0))
        return WORD(iface, 100) == 1;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 40)))
        return 0;
    step = WORD(iface, 40);
    lines = iface + 3168;
    if (!show) {
        InterfaceWeaponSelect(iface, 0, 0);
        if (step < 0) {
            if (!gMultiPlayerFlag)
                iInterfaceRadarDeactivate(iface);
            {
                int32_t offset;
                uint8_t *p;

                /* FORCED: goto loop - a for/while lets loop.c reduce the offset to a pointer giv (retail keeps n and offset bivs, addu a1,s4,s0) */
                n = 0;
                offset = 12;
            next:
                p = lines + offset;
                if (WORD(p, 0))
                    EGSDisplayDeletePoly(WORD(iface, 28), p);
                n++;
                offset += 24;
                if (n < 4)
                    goto next;
            }
            return 0;
        }
        iDeleteTargetCursor(iface);
    } else if (step == 0) {
        /* FORCED: one reused temp and single-use p0..p4 staging the packed words (plain 'c0 = x | ((y + 6) << 16)' form: 36 words differ) */
        uint32_t x, y, temp, p0, p1, p2, p3, p4, p5, c0, c1, c2, c3, c4;

        if (!gMultiPlayerFlag)
            iInterfaceRadarActivate(iface);
        iCreateLines(iface + 3180, 4, UWORD(iface, 3168), 1, *(uint8_t **)(iface + 28));
        x = UWORD(iface, 12);
        y = UWORD(iface, 16);
        temp = y + 6;
        p0 = temp << 16;
        temp = y + 10;
        p1 = temp << 16;
        temp = y + 21;
        p2 = temp << 16;
        temp = y + 25;
        p3 = temp << 16;
        temp = y + 36;
        p4 = temp << 16;
        temp = y + 40;
        x += 7;
        x = (uint16_t)x;
        c0 = x | p0;
        c1 = x | p1;
        c2 = x | p2;
        c3 = x | p3;
        c4 = x | p4;
        p5 = x | (temp << 16);
        UWORD(iface, 168) = c0;
        UWORD(iface, 164) = c0;
        UWORD(iface, 136) = c0;
        UWORD(iface, 132) = c0;
        UWORD(iface, 176) = c1;
        UWORD(iface, 172) = c1;
        UWORD(iface, 144) = c1;
        UWORD(iface, 140) = c1;
        UWORD(iface, 200) = c2;
        UWORD(iface, 196) = c2;
        UWORD(iface, 208) = c3;
        UWORD(iface, 204) = c3;
        UWORD(iface, 232) = c4;
        UWORD(iface, 228) = c4;
        UWORD(iface, 240) = p5;
        UWORD(iface, 236) = p5;
    }
    center = UWORD(iface, 744);
    box = (SfRgBox *)(iface + 2320);
    tri = (SfRgTri *)(iface + 2384);
    /* FORCED: w/h reused for each stage (dx/dy, then ix/iy, then w = arm) as in SF1's twin - separate variables tie dy/iy to the division temporaries */
    w = step * 2;
    h = step * 20 / 12;
    box[0].xy[0] = AddXY(center, XY(-w, -h));
    box[0].xy[1] = AddXY(center, XY(w, -h));
    box[0].xy[2] = AddXY(center, XY(-w, h));
    box[0].xy[3] = AddXY(center, XY(w, h));
    tri->xy1 = AddXY(center, XY(-w, -h));
    tri->xy2 = AddXY(center, XY(w, -h));
    line = (SfRgLine *)(iface + 2420);
    line->xy0 = AddXY(center, XY(-w, 0));
    line->xy1 = AddXY(center, XY(w - 1, 0));

    w = step * 18 / 12 * step / 12;
    h = step * 15 / 12 * step / 12;
    box[1].xy[0] = AddXY(center, XY(-w, -h));
    box[1].xy[1] = AddXY(center, XY(w, -h));
    box[1].xy[2] = AddXY(center, XY(-w, h));
    box[1].xy[3] = AddXY(center, XY(w, h));

    /* FORCED: zero clamp of length spelled as a block-local t/mask/and (if/?:/MAX forms fold to MAX and branch; retail has slt/negu/and) */
    {
        int32_t t = h - 7;
        int32_t mask = -(t > 0);

        length = t & mask;
    }
    w = length ? 9 : 0;
    for (n = 1; n < 5; n++) {
        line[n].xy0 = AddXY(center, XY((n & 1) ? w : -w, (n & 1) ? length : -length));
        line[n].xy1 = AddXY(center, XY((n & 2) ? w : -w, (n & 2) ? -length : length));
    }
    if (!gMultiPlayerFlag) {
        uint32_t x, y;
        int32_t len;

        x = UWORD(iface, 12);
        y = UWORD(iface, 16) + 6;
        UWORD(lines, 28) = XY(x, y);
        len = (step << 2) / 12 * 4 - 12;
        UWORD(lines, 32) = XY(x, y + step * 30 / 12);
        line = (SfRgLine *)(lines + 12);
        for (n = 1; n < 4; n++) {
            if (len > 0) {
                line[n].xy0 = XY(x + 1, y);
                line[n].xy1 = XY(x + len, y);
            } else {
                line[n].xy1 = 0x04000400;
                line[n].xy0 = 0x04000400;
            }
            y += 15;
        }
    }
    iInterfaceWeaponPlace(iface);
    if (WORD(iface, 3144) != -1)
        iInterfaceCountdownPlace(iface, iface + 2952);
    return 1;
}

/* SF3 unit: interface_animate_scope_no_zoom | iAnimateScopeNoZoom */
#include "sf2/recovered.h"

/* SF3 retail 0x8005F518, 652 bytes. Ported from SF2 round 42 at
 * 0x8005DEA4, named iAnimateScopeNoZoom in the SF2 January SYPHON.MAP.
 * SF3 shifts the interface primitive base from +0xC5C to +0xC60 and
 * the hide-state field from +0x60 to +0x64. All other body code is shared.
 * Animates the four-line scope crosshair, builds and registers the line
 * primitives on entry, sizes the cross arms and fades their colours.
 * Callee aliases bind the existing SF3 names. */
int32_t iAnimateScopeNoZoom(uint8_t *obj, uint8_t arg1)
{
    extern int32_t sfFactor(int32_t, int32_t *) __asm__("iModifyAnimateFactor");
    extern void sfAddPoly(uint8_t *, uint8_t *) __asm__("EGSDisplayAddPoly");
    extern void sfLineG(uint8_t *, int32_t, int32_t, int32_t, int32_t) __asm__("EGSDisplayBuildLineG");
    extern int32_t sfInterp(int32_t, int32_t, int32_t, int32_t) __asm__("iInterpColor");
    extern void sfDelDoodads(uint8_t *) __asm__("iDeleteDoodads");
    uint8_t *base;
    uint8_t *p;
    int32_t i;
    int32_t level;
    int32_t a;
    int32_t d;
    int32_t x;
    int32_t color;

    base = obj + 0xC60;
    if (*(int32_t *)(obj + 0x2C) < 0) {
        for (i = 0; i < 2; i++) {
            if (*(int32_t *)(base + i * 0x1C + 0x7EC) != 0) {
                return *(int32_t *)(obj + 0x64) == 2;
            }
        }
    }
    if ((uint8_t)sfFactor(arg1, (int32_t *)(obj + 0x2C)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x2C);
    if (arg1 != 0) {
        if (level == 0) {
            color = 0x5000FF00;
            for (i = 0; i < 4; i++) {
                p = base + 0x7EC + i * 0x1C;
                sfLineG(p, color, 0x04000400, 0x04000400, 0);
                *(uint8_t *)(p + 0xF) |= 2;
                if (i == 0) {
                    *(int16_t *)(p + 6) = 1;
                }
                if (*(int32_t *)p == 0) {
                    sfAddPoly(*(uint8_t **)(obj + 0x1C), p);
                }
            }
        }
    } else if (level < 0) {
        sfDelDoodads(obj);
        return 0;
    }
    if (level < 9) {
        a = *(int32_t *)(obj + 0x14) + 0x18;
        *(int32_t *)(base + 0x804) = a & 0xFFFF;
        *(int32_t *)(base + 0x820) = -a & 0xFFFF;
        d = (*(int32_t *)(obj + 0x14) + 0x1D) * level / 8;
        x = (a - d) & 0xFFFF;
        d -= a;
        d &= 0xFFFF;
        *(int32_t *)(base + 0x7FC) = x;
        *(int32_t *)(base + 0x818) = d;
        a = *(int32_t *)(obj + 0x18) + 0x14;
        *(int32_t *)(base + 0x83C) = a << 16;
        *(int32_t *)(base + 0x858) = -a << 16;
        d = (*(int32_t *)(obj + 0x18) + 0x18) * level / 8;
        x = (a - d) << 16;
        d -= a;
        d <<= 16;
        *(int32_t *)(base + 0x834) = x;
        *(int32_t *)(base + 0x850) = d;
    }
    if (level >= 8) {
        color = sfInterp(0xFF00, 0x106010, 4, level - 8);
        color |= 0x50000000;
        for (i = 0; i < 4; i++) {
            p = base + 0x7EC + i * 0x1C;
            *(int32_t *)(p + 0xC) = color;
            *(uint8_t *)(p + 0xF) |= 2;
        }
    }
    return 1;
}

/* SF3 unit: i_animate_ir | iAnimateIR */
#include "sf3/recovered.h"

/* iAnimateIR: SF2 SYPHON.MAP name (SF2 main c7c3889 src/recovered/sf2_i_animate_ir.c, blob 641f9ca6; opcode
 * shape identical in SF3). SF3 shifts (claude match-main round 11): interface primitive base +3168 (SF2 +3164), IR view
 * mode +88 (+84), state +3164 (+3160), hide state +100 (+96). The routine was the first 2,140 bytes of the inventory unit
 * at 0x8005F7A4 (jr ra / next prologue at 0x80060000). No register variables, asm statements or volatile.
 */
int32_t iAnimateIR(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) do { if (!WORD(p, 0)) EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern int InterfaceIRView(char *, int);
    extern int32_t gInfraredMode;
    extern void iDeleteDoodads(uint8_t *);
    uint32_t shade, color;
    uint8_t *base = iface + 3168;
    uint8_t *p;
    int32_t i, level, angle, sine, cosine, x, y, ox, oy;

    if (WORD(iface, 48) < 0) {
        for (i = 0; i < 24; ++i)
            if (WORD(base + i * 32, 972))
                return WORD(iface, 100) == 3;
        for (i = 0; i < 8; ++i)
            if (WORD(base + i * 28, 1804))
                return WORD(iface, 100) == 3;
        for (i = 0; i < 4; ++i)
            if (WORD(base + i * 28, 2028))
                return WORD(iface, 100) == 3;
    }
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 48)))
        return 0;
    level = WORD(iface, 48);
    if (show) {
        if (!level) {
            int32_t left, right, top, bottom;
            uint8_t *tri;
            for (i = 0; i < 24; ++i) {
                p = base + (972 + i * 32);
                if (i == 20)
                    HALF(p, 6) = 2;
                else if (!i)
                    HALF(p, 6) = 0;
                if (i < 20) {
                    WORD(p, 12) = 0x2840ff40;
                    HALF(p, 4) = 2;
                } else {
                    WORD(p, 12) = 0x28000000;
                    HALF(p, 4) = 7;
                }
                base[i * 32 + 987] |= 2;
                ADD(p);
            }
            for (i = 0; i < 8; ++i) {
                p = base + (1804 + i * 28);
                WORD(p, 12) = 0x20000000;
                HALF(p, 4) = 7;
                p[15] |= 2;
                if (!i)
                    HALF(p, 6) = 2;
                ADD(p);
            }
            for (i = 0; i < 4; ++i) {
                p = base + (2028 + i * 28);
                WORD(p, 12) = 0x5040ff40;
                WORD(p, 20) = WORD(p, 24) = 0;
                p[15] |= 2;
                if (!i)
                    HALF(p, 6) = 1;
                ADD(p);
            }
            WORD(iface, 88) = gInfraredMode;
            InterfaceIRView((char *)iface, 1);
            WORD(iface, 3164) = 3;
            left = WORD(iface, 12) - 50;
            right = WORD(iface, 20) + 50;
            top = WORD(iface, 16) - 50;
            bottom = WORD(iface, 24) + 50;
            WORD(base, 1628) = XY(left, top);
            WORD(base, 1632) = XY(right, top);
            WORD(base, 1636) = XY(left, -70);
            WORD(base, 1640) = XY(right, -70);
            WORD(base, 1660) = XY(left, 70);
            WORD(base, 1664) = XY(right, 70);
            WORD(base, 1668) = XY(left, bottom);
            WORD(base, 1672) = XY(right, bottom);
            WORD(base, 1692) = XY(left, -70);
            WORD(base, 1696) = XY(left, 70);
            WORD(base, 1700) = XY(-120, -70);
            WORD(base, 1704) = XY(-120, 70);
            WORD(base, 1724) = XY(120, -70);
            WORD(base, 1728) = XY(120, 70);
            WORD(base, 1732) = XY(right, -70);
            WORD(base, 1736) = XY(right, 70);
            angle = 0;
            tri = base + 1804;
            ox = 120;
            oy = 60;
            for (i = 0; i < 3; ++i) {
                if (i) {
                    angle += 512;
                    sine = rsin(angle);
                    cosine = rcos(angle);
                    ox = cosine * 12 / 4096;
                    ox += 108;
                    oy = sine * 10 / 4096;
                    oy += 60;
                    WORD(tri, 24) = XY(-ox, -oy);
                    WORD(tri, 52) = XY(-ox, oy);
                    WORD(tri, 80) = XY(ox, -oy);
                    WORD(tri, 108) = XY(ox, oy);
                    tri += 112;
                }
                if (i < 2) {
                    WORD(tri, 20) = XY(-ox, -oy);
                    WORD(tri, 48) = XY(-ox, oy);
                    WORD(tri, 76) = XY(ox, -oy);
                    WORD(tri, 104) = XY(ox, oy);
                    ox = 120;
                    oy = 70;
                    WORD(tri, 16) = XY(-ox, -oy);
                    WORD(tri, 44) = XY(-ox, oy);
                    WORD(tri, 72) = XY(ox, -oy);
                    WORD(tri, 100) = XY(ox, oy);
                }
            }
        } else if (level == 12) {
            for (i = 20; i < 24; ++i) {
                p = base + (972 + i * 32);
                WORD(p, 12) = 0x28000000;
            }
            for (i = 0; i < 8; ++i) {
                p = base + (1804 + i * 28);
                WORD(p, 12) = 0x20000000;
            }
        }
    } else if (level < 0) {
        iDeleteDoodads(iface);
        InterfaceIRView((char *)iface, WORD(iface, 88));
        WORD(iface, 88) = 0;
        WORD(iface, 3164) = 3;
        return 0;
    }
    if (level < 12) {
        union PrimitiveColor {
            uint32_t rgb;
            uint8_t bytes[4];
        };
        color = level * 255 / 12 * level / 12;
        shade = (uint8_t)color;
        color = (shade << 16) | (shade << 8) | shade | 0x28000000;
        {
            struct Quad {
                int32_t header[3];
                union PrimitiveColor color;
                int32_t vertices[4];
            } *prim = (struct Quad *)(base + 1612);
            for (i = 0; i < 4; ++i) {
                prim[i].color.rgb = color;
                prim[i].color.bytes[3] |= 2;
            }
        }
        color = (color & 0xffffff) | 0x20000000;
        {
            struct Triangle {
                int32_t header[3];
                union PrimitiveColor color;
                int32_t vertices[3];
            } *prim = (struct Triangle *)(base + 1804);
            for (i = 0; i < 8; ++i) {
                prim[i].color.rgb = color;
                prim[i].color.bytes[3] |= 2;
            }
        }
    }
    {
        p = base + 972;
        level = level * -1024 / 12;
        sine = 0;
        cosine = 4096;
        x = 30;
        ox = 34;
        y = 0;
        oy = 0;
        for (i = 0; i <= 10; i++) {
            if (i) {
                angle = i * level / 10;
                sine = rsin(angle);
                cosine = rcos(angle);
                x = cosine * 30 / 4096;
                ox = cosine * 34 / 4096;
                y = sine * 25 / 4096;
                oy = sine * 28 / 4096;
                WORD(p, 24) = XY(x, y);
                WORD(p, 56) = XY(-x, -y);
                WORD(p, 28) = XY(ox, oy);
                WORD(p, 60) = XY(-ox, -oy);
                p += 64;
            } else {
                int32_t dx = cosine * 42 / 4096, dy = sine * 34 / 4096;
                WORD(base, 2044) = XY(dx, dy);
                WORD(base, 2072) = XY(-dx, -dy);
            }
            if (i < 10) {
                WORD(p, 16) = XY(x, y);
                WORD(p, 48) = XY(-x, -y);
                WORD(p, 20) = XY(ox, oy);
                WORD(p, 52) = XY(-ox, -oy);
            } else {
                int32_t dx = cosine * 42 / 4096, dy = sine * 34 / 4096;
                WORD(base, 2100) = XY(dx, dy);
                WORD(base, 2128) = XY(-dx, -dy);
            }
        }
    }
    return 1;
#undef ADD
#undef HALF
#undef WORD
#undef XY
}

/* SF3 unit: sf_func_80060000 | sf_func_80060000 */
#include "sf3/main_names.h"
/* sf_func_80060000 (SF3 0x80060000, 2,204 bytes): SF3-only interface animation for hide state 7 (between iAnimateBinoculars (6)
 * and iAnimateMenu (8)); no SF1/SF2 counterpart. The name describes the ring, not the item. Written fresh in the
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

int32_t InterfaceAnimateState7Ring(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
    uint32_t c2, c4, c12;
    uint8_t *base = iface + 3168;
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
/* SF3 unit: sf_func_8006089c | sf_func_8006089C */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

static inline int32_t atLeast(int32_t value, int32_t low)
{
    if (value < low)
        value = low;
    return value;
}

static inline int32_t atMost(int32_t value, int32_t high)
{
    if (value > high)
        return high;
    return value;
}

/* sf_func_8006089C (SF3 0x8006089C, 980 bytes): interface mode-5 scope overlay animation callback (SF3-only, directly
 * before iAnimateScope). Steps the animate factor, on open/close sets the HUD colours,
 * plays sound 35 / deletes doodads, then sizes the 28-line reticle and the four corner brackets from the factor and
 * publishes the inner half extents to D_80121E6A/D_80121E6C. Fresh C (claude match-main rounds 11-13).
 */
int32_t InterfaceAnimateMode5Reticle(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void SysPlaySong(int, int, int, int);
    extern void iDeleteDoodads(uint8_t *);
    extern int16_t D_80121E6A, D_80121E6C;
    uint8_t *base = iface + 3168;
    uint8_t *view;
    /* FORCED: level * 16 is held in the register-bound local l16 ($12/t4, 1 register hint) and kept live by one
     * empty asm statement after the clamps (1 empty asm), so the two divide high-part temporaries take t2/t3 and
     * the shared level*16 takes t4 as in retail. Best natural result: 8/245 words (only the t2/t3/t4 numbering,
     * ~30 forms in rounds 12-13). */
    register int32_t l16 asm("t4");
    int32_t i, level, w, h, ax, ay, bx, by, cx, cy;

    if (WORD(iface, 56) < 0 && WORD(iface, 3276))
        return WORD(iface, 100) == 5;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 56)))
        return 0;
    view = **(uint8_t ***)(*(uint8_t **)(iface + 32) + 248);
    level = WORD(iface, 56);
    if (!level && show) {
        *(uint16_t *)(view + 6) |= 0x20;
        iInterfaceHUDColor(iface, 0x1e5080, 0xa0a030, 0x808080);
        SysPlaySong(2, 35, 0, 0);
        for (i = 0; i < 28; ++i) {
            EGSDisplayBuildLineF(base + 108 + i * 24, 0x4daeff, 0, 0);
            EGSDisplayAddPoly(*(uint8_t **)(iface + 28), base + 108 + i * 24);
        }
        WORD(base, 124) = XY(0, 120);
        WORD(base, 148) = XY(0, -120);
        WORD(base, 268) = XY(192, 0);
        WORD(base, 292) = XY(-192, 0);
    } else if (level < 0 && !show) {
        *(uint16_t *)(view + 6) &= ~0x20;
        iInterfaceHUDColor(iface, 0x503028, 0xe77e6b, 0xd0d0d0);
        iDeleteDoodads(iface);
    }
    w = 120 - level * 10;
    w = atLeast(w, 41);
    WORD(base, 128) = XY(0, w);
    WORD(base, 152) = XY(0, -w);
    WORD(base, 172) = XY(-42, w);
    WORD(base, 176) = XY(42, w);
    WORD(base, 196) = XY(-42, -w);
    WORD(base, 200) = XY(42, -w);
    l16 = level * 16;
    h = 192 - l16;
    h = atLeast(h, 81);
    WORD(base, 272) = XY(h, 0);
    WORD(base, 296) = XY(-h, 0);
    WORD(base, 316) = XY(h, 10);
    WORD(base, 320) = XY(h, -10);
    WORD(base, 340) = XY(-h, 10);
    WORD(base, 344) = XY(-h, -10);
    ax = level * 81 / 12;
    bx = level * 32 / 12;
    ay = level * 41 / 12;
    bx = atMost(bx, 16);
    by = l16 / 12;
    by = atMost(by, 8);
    cx = ax - bx;
    cy = ay - by;
    cx = cx < 0 ? 0 : cx;
    cy = cy < 0 ? 0 : cy;
    __asm__("" : : "r"(l16));
    D_80121E6A = ax - 1;
    D_80121E6C = ay - 1;
    WORD(base, 604) = WORD(base, 628) = XY(-ax, -ay);
    WORD(base, 608) = XY(-ax, -cy);
    WORD(base, 632) = XY(-cx, -ay);
    WORD(base, 652) = WORD(base, 676) = XY(ax, -ay);
    WORD(base, 656) = XY(ax, -cy);
    WORD(base, 680) = XY(cx, -ay);
    WORD(base, 700) = WORD(base, 724) = XY(ax, ay);
    WORD(base, 704) = XY(ax, cy);
    WORD(base, 728) = XY(cx, ay);
    WORD(base, 748) = WORD(base, 772) = XY(-ax, ay);
    WORD(base, 752) = XY(-ax, cy);
    WORD(base, 776) = XY(-cx, ay);
    return 1;
#undef XY
#undef WORD
}
/* SF3 unit: i_animate_scope | iAnimateScope */
#include "sf3/recovered.h"

/* iAnimateScope: SF2 SYPHON.MAP name (SF2 main c7c3889 src/recovered/i_animate_scope.c, blob 39c08fe3; opcode shape
 * identical in SF3). SF3 shifts (claude match-main round 11): interface primitive base +3168 (SF2 +3164), busy word
 * +4140 (+4136), hide state +100 (+96), the three cleared corner words +4988..+4996 (+4984..+4992). D_80117478 / D_8013C36C
 * are the SF3 scope window slots and message pointers (SF2 scopeWindows / scopeMessages). One documented register hint
 * (priority in $23, kept from SF2); no asm statements or volatile.
 */
int32_t iAnimateScope(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ARC(n, a)                                                                                            \
    do {                                                                                                     \
        int32_t cosine;                                                                                      \
        int32_t angle;                                                                                       \
        angle = (a);                                                                                         \
        sine = rsin(angle);                                                                                  \
        cosine = rcos(angle);                                                                                \
        WORD(poly, n) = XY((cosine * width / 4096), (sine * height / 4096));                                 \
        WORD(poly, n + 4) = XY((cosine * 350 / 4096), (sine * 200 / 4096));                                  \
    } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void SysPlaySong(int, int, int, int);
    extern void iDeleteDoodads(uint8_t *);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern int32_t D_80117478[];
    extern const char *D_8013C36C[];
    extern int32_t TextAddString(int32_t, const char *, int32_t, void *);
    extern uint8_t *iCreateLines(uint8_t *, int, unsigned int, int, uint8_t *);
    uint8_t *base = iface + 3168;
    int32_t sx, sy;
    int32_t i, level, width, height, angle, sine, cosine, x, y, rx, ry;
    uint32_t dark, light, text;
    uint8_t *lines;

    if (WORD(iface, 52) < 0 && WORD(iface, 4140))
        return WORD(iface, 100) == 4;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 52)))
        return 0;
    level = WORD(iface, 52);
    sx = WORD(iface, 20) - WORD(iface, 12);
    width = sx < 240 ? sx / 2 : 120;
    sy = WORD(iface, 24) - WORD(iface, 16);
    height = sy < 180 ? sy / 2 : 90;
    if (show) {
        int32_t *slot = &D_80117478[WORD(iface, 0)];
        if (*slot == -1) {
            int32_t window;
            int32_t left;
            int32_t top;
            left = WORD(iface, 4) + 4;
            top = WORD(iface, 8);
            window = TextAddWindow(left - width, top - 5, 100, 50);
            *slot = window;
            TextSetWindowMini(window, 1);
            TextSetWindowColor(window, 255, 174, 77);
            TextAddString(window, D_8013C36C[6], 30, 0);
            TextAddString(window, D_8013C36C[7], 20, 0);
            TextAddString(window, D_8013C36C[8], 20, 0);
            TextAddString(window, D_8013C36C[9], 25, 0);
        }
        if (!level) {
            /* The routine's one documented register hint (from the SF2 source): retail keeps the poly priority 7 in s7. */
            register int priority __asm__("$23");
            uint32_t fill;
            SysPlaySong(2, 35, 0, 0);
            for (i = 0; i < 26; ++i) {
                uint8_t *p = base + (972 + i * 32);
                WORD(p, 12) = 0x28000000;
                *(int16_t *)(p + 4) = 7;
                p[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
            }
            i = 0;
            fill = 0x204daeff;
            priority = 7;
            for (; i < 1; ++i) {
                uint8_t *p = base + (1804 + i * 28);
                WORD(p, 12) = fill;
                *(int16_t *)(p + 4) = priority;
                p[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), p);
                WORD(p, 16) = WORD(p, 20) = WORD(p, 24) = 0x04000400;
            }
            iCreateLines(base + 108, 21, 0x4daeff, 1, *(uint8_t **)(iface + 28));
        }
    } else {
        int32_t *slot = &D_80117478[WORD(iface, 0)];
        if (*slot != -1) {
            TextRemoveWindowNow(*slot);
            *slot = -1;
        }
        WORD(iface, 4988) = WORD(iface, 4992) = WORD(iface, 4996) = 0x04000400;
        if (level < 0)
            iDeleteDoodads(iface);
    }
    dark = iInterpColor(0x503028, 0x1e5080, 12, level);
    light = iInterpColor(0xe77e6b, 0x4daeff, 12, level);
    text = iInterpColor(0xd0d0d0, 0x20d0d0, 12, level);
    iInterfaceHUDColor(iface, dark, light, text);
    for (i = 0; i < 26; i++) {
        uint8_t *poly = base + (972 + i * 32);
        int32_t start = i * 12;
        if (show) {
            int32_t cosine;
            int32_t angle;
            uint32_t packed;
            int32_t phase;
            angle = i * 4096 / 26;
            sine = rsin(angle);
            cosine = rcos(angle);
            WORD(poly, 16) = XY((cosine * width / 4096), (sine * height / 4096));
            packed = XY((cosine * 350 / 4096), (sine * 200 / 4096));
            WORD(poly, 20) = packed;
            angle = (start + level) * 4096 / 312;
            phase = angle;
            ARC(24, phase);
        } else {
            int32_t cosine;
            int32_t angle;
            uint32_t packed;
            int32_t phase;
            angle = (i + 1) * 4096 / 26;
            sine = rsin(angle);
            cosine = rcos(angle);
            WORD(poly, 24) = XY((cosine * width / 4096), (sine * height / 4096));
            packed = XY((cosine * 350 / 4096), (sine * 200 / 4096));
            WORD(poly, 28) = packed;
            phase = start + 12;
            start = phase - level;
            angle = start * 4096 / 312;
            phase = angle;
            ARC(16, phase);
        }
    }
    {
        int32_t sine, cosine, angle;
        lines = base + 108;
        if (level > 4) {
            int32_t duration = 8;
            angle = level - 4 < duration ? (level - 4) * 512 / duration : 512;
        } else {
            angle = 0;
        }
        sine = rsin(angle);
        cosine = rcos(angle);
        rx = level < 4 ? level * 7 / 4 : 7;
        ry = level < 4 ? level * 6 / 4 : 6;
        x = cosine * rx / 4096;
        y = sine * ry / 4096;
        WORD(lines, 16) = XY(x, y);
        WORD(lines, 40) = XY(x, -y);
        WORD(lines, 64) = XY(-x, y);
        WORD(lines, 88) = XY(-x, -y);
        x = sine * rx / 4096;
        y = cosine * ry / 4096;
        WORD(lines, 112) = XY(x, y);
        WORD(lines, 136) = XY(x, -y);
        WORD(lines, 160) = XY(-x, y);
        WORD(lines, 184) = XY(-x, -y);
        rx = level < 4 ? level * 20 / 4 : 20;
        ry = level < 4 ? level * 20 / 4 : 20;
        x = cosine * rx / 4096;
        y = sine * ry / 4096;
        WORD(lines, 20) = XY(x, y);
        WORD(lines, 44) = XY(x, -y);
        WORD(lines, 68) = XY(-x, y);
        WORD(lines, 92) = XY(-x, -y);
        x = sine * rx / 4096;
        y = cosine * ry / 4096;
        WORD(lines, 116) = XY(x, y);
        WORD(lines, 140) = XY(x, -y);
        WORD(lines, 164) = XY(-x, y);
        WORD(lines, 188) = XY(-x, -y);
    }
    {
        uint8_t *segment = base + 300, *tick = base + 444;
        int32_t delta = level * -398 / 12;
        for (i = 0; i < 7; ++i) {
            int32_t x, y, sine;
            angle = i * delta / 6 - 170;
            sine = rsin(angle);
            cosine = rcos(angle);
            x = (width - 10) * cosine / 4096;
            y = (height - 9) * sine / 4096;
            WORD(tick, 16) = XY(x, y);
            x = (width - 5) * cosine / 4096;
            y = (height - 4) * sine / 4096;
            angle = XY(x, y);
            WORD(tick, 20) = angle;
            tick += 24;
            if (i > 0) {
                WORD(segment, 20) = angle;
                segment += 24;
            }
            if (i < 6)
                WORD(segment, 16) = angle;
        }
    }
    return 1;
#undef ARC
#undef XY
#undef WORD
}

/* SF3 unit: i_animate_binoculars | iAnimateBinoculars */
#include "sf3/recovered.h"

/* iAnimateBinoculars (SF3 0x80061780, 1476 bytes): binocular overlay animation callback.
 * Ported from SF2 iAnimateBinoculars (0x8005F4A4); SF3 interface offsets +4 (base 3168, 4140, 100, 88).
 */
int32_t iAnimateBinoculars(uint8_t *iface, uint8_t show)
{
    /* FORCED: rx/ry/angle are loaded with their constants (150, 165, -2048, 553) one statement before the
     * arithmetic that uses them, so gcc multiplies by a register as retail does. The natural forms (literal
     * constants, named constant locals at the top, inline helpers taking the constant) give 279-372 word diffs
     * with a different frame. */
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void SysPlaySong(int, int, int, int);
    extern void iDeleteDoodads(uint8_t *);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void TextMoveString(uint32_t, int32_t, int32_t);
    uint8_t *base = iface + 3168;
    uint8_t *poly;
    int32_t i, rx, ry, angle;
    int32_t level, sine, cosine, x, y, outer_x, outer_y;
    uint32_t dark, light, text;

    if (WORD(iface, 60) < 0 && WORD(iface, 4140))
        return WORD(iface, 100) == 6;
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 60)))
        return 0;
    level = WORD(iface, 60);
    if (show) {
        if (!level) {
            SysPlaySong(2, 35, 0, 0);
            for (i = 0; i < 26; i++) {
                uint8_t *poly = base + (972 + i * 32);
                WORD(poly, 12) = 0x28000000;
                *(int16_t *)(poly + 4) = 7;
                poly[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), poly);
            }
            for (i = 0; i < 7; i++) {
                uint8_t *poly = base + (1804 + i * 28);
                WORD(poly, 12) = 0x20000000;
                *(int16_t *)(poly + 4) = 7;
                poly[15] &= ~2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 28), poly);
            }
        }
    } else if (level < 0) {
        iDeleteDoodads(iface);
    }
    dark = iInterpColor(0x503028, 0x3c3c80, 12, level);
    light = iInterpColor(0xe77e6b, 0x8080ff, 12, level);
    text = iInterpColor(0xd0d0d0, 0x2020d0, 12, level);
    iInterfaceHUDColor(iface, dark, light, text);

    /* Each arc segment has a quad and its mirror across the screen centre. */
    poly = base + 972;
    for (i = 0; i <= 13; i++) {
        angle = i * 2048 / 13 - 1024;
        rx = 150;
        ry = 165;
        rx = 230 - level * rx / 12;
        ry = 230 - level * ry / 12;
        sine = rsin(angle);
        cosine = rcos(angle);
        x = cosine * rx / 4096 + 60;
        y = sine * ry / 4096;
        angle = -2048;
        angle = -1024 - i * angle / 13;
        sine = rsin(angle);
        cosine = rcos(angle);
        outer_x = cosine * 230 / 4096;
        outer_y = sine * 230 / 4096;
        if (i) {
            WORD(poly, 24) = XY(x, y);
            WORD(poly, 28) = XY(outer_x, outer_y);
            WORD(poly, 56) = XY(-x, y);
            WORD(poly, 60) = XY(-outer_x, outer_y);
            poly += 64;
        } else {
            WORD(base, 1988) = XY(outer_x, outer_y);
            WORD(base, 1992) = XY(x, y);
            WORD(base, 1996) = XY(-x, y);
            if (WORD(iface, 88) != -1) {
                int32_t top = WORD(iface, 8) + 2;
                TextMoveString(WORD(iface, 88), WORD(iface, 4), y + top);
            }
        }
        if (i < 13) {
            WORD(poly, 16) = XY(x, y);
            WORD(poly, 20) = XY(outer_x, outer_y);
            WORD(poly, 48) = XY(-x, y);
            WORD(poly, 52) = XY(-outer_x, outer_y);
        }
    }
    {
        uint8_t *poly = base + 1804;
        int32_t x, y, angle, rx, ry, sine, cosine;

        for (i = 0; i <= 3; i++) {
            angle = 553;
            rx = 150;
            ry = 165;
            angle = i * angle / 3 + 1024;
            rx = 230 - level * rx / 12;
            ry = 230 - level * ry / 12;
            sine = rsin(angle);
            cosine = rcos(angle);
            x = cosine * rx / 4096 + 60;
            y = sine * ry / 4096;
            if (x < 0) {
                y -= x;
                x = 0;
            }
            if (i) {
                WORD(poly, 20) = XY(x, y);
                WORD(poly, 48) = XY(-x, y);
                poly += 56;
            }
            if (i < 3) {
                WORD(poly, 16) = XY(x, y);
                WORD(poly, 44) = XY(-x, y);
                WORD(poly, 24) = 230 << 16;
                WORD(poly, 52) = 230 << 16;
            }
        }
    }
    return 1;
#undef WORD
#undef XY
}

/* SF3 unit: i_animate_menu | iAnimateMenu */
#include "sf3/recovered.h"

/* iAnimateMenu (SF3 0x80061D44, 2332 bytes): menu overlay animation callback.
 * Ported from SF2 iAnimateMenu (0x8005FA68, 2224 bytes). SF3 changes: the line count is 5 or 6 by the byte flag D_80121B78 and scales
 * the drawn-line counts (lines * step * 4 / 12 instead of step * 2); interface offsets +4; menu block offsets +3288.
 */
int32_t iAnimateMenu(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) EGSDisplayAddPoly((uint8_t *)gTextCamera, (p))
#define ACTIVE(p) WORD((p), 0)
#define ENABLE(n) do { if (!ACTIVE(base + (n))) ADD(base + (n)); } while (0)
#define DISABLE(n) do { if (ACTIVE(base + (n))) EGSDisplayDeletePoly(gTextCamera, base + (n)); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void InterfaceSetupBorder(int32_t, const uint8_t *, uint8_t *, uint8_t *, const uint8_t *);
    extern void InterfaceSetupGrid(uint8_t *, int, int, int, int, int, int, int, int);
    extern void InterfaceAnimateGrid(int, int, int, uint32_t *);
    extern void InterfaceAnimateBorder(int, int, uint32_t *, uint32_t *);
    extern void iInterfaceUpdateRadar(uint8_t *);
    extern uint8_t *D_80117688;
    extern const uint8_t D_8010D1AC[];
    uint8_t *base;
    uint8_t *menu, *line;
    extern uint8_t D_80121B78;
    int32_t i, step, phase, old_count, count;
    int32_t lines = 6;

    if (D_80121B78)
        lines = 5;
    base = iface + 3168;

    if (!D_80117688)
        return show;
    if (WORD(iface, 68) < 0) {
        uint8_t active = WORD(iface, 100) == 8;
        for (i = 0; i < 6; i++) {
            if (WORD(base + i * 24, 108))
                return active;
        }
    }
    step = WORD(iface, 68);
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 68)))
        return 0;
    old_count = step > 0 ? lines * (step << 2) / 12 : 0;
    step = WORD(iface, 68);
    phase = step * 30 / 12;
    count = lines * (step << 2) / 12;
    menu = D_80117688;
    if (step <= 0) {
        if (show) {
            InterfaceSetupBorder(30, D_8010D1AC, menu + 22960, menu + 24400, menu + 0x1e6b0);
            WORD(menu, 22976) = XY(40, -80);
            WORD(menu, 22992) = XY(44, -86);
            InterfaceSetupGrid(menu + 25840, 16, 18, -161, 40, -99, 92, 11, 9);
            InterfaceSetupGrid(menu + 26656, 10, 8, 39, 160, -89, -3, 5, 8);
            EGSDisplayBuildLineF(base + 108, 0xf060f0, 0x04000400, 0x04000400);
            for (i = 1; i < 36; i++)
                EGSDisplayBuildLineF(base + (108 + i * 24), 0xb4645a, 0x04000400, 0x04000400);
            ENABLE(108);
            return 1;
        }
        if (step < 0)
            return 0;
    }
    if (WORD(iface, 2320))
        iInterfaceUpdateRadar(iface);
    InterfaceAnimateBorder(step, 30, (uint32_t *)(menu + 22960), (uint32_t *)(menu + 24400));
    InterfaceAnimateGrid(step, 16, 18, (uint32_t *)(menu + 25840));
    InterfaceAnimateGrid(step, 10, 8, (uint32_t *)(menu + 26656));
    line = menu + 25072;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    line = menu + 25192;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    if (show) {
        /* Each new phase also extends the lines started in the earlier phases. */
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            ENABLE(132);
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + (phase - 26) * -56 / 4, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            ENABLE(180);
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + (phase - 10) * -115 / 20, 97);
            /* fall through */
        case 8: case 9:
            ENABLE(204);
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + (phase - 8) * 8 / 22);
            /* fall through */
        case 6: case 7:
            ENABLE(228);
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + (phase - 6) * -81 / 24);
        }
        ENABLE(156);
        WORD(base, 172) = XY(35, -95);
        WORD(base, 176) = XY(35 + phase * 78 / 30, -95);
        line = menu + 27088;
        for (i = old_count; i < count; i++)
            ADD(line + i * 24);
        if (i < 12) {
            WORD(base, 124) = WORD(line + i * 24, 16);
            WORD(base, 128) = WORD(line + i * 24, 20);
        } else {
            EGSDisplayDeletePoly(gTextCamera, base + 108);
        }
    } else {
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            i = (phase - 25) * -56 / 5;
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + i, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            i = (phase - 9) * -115 / 21;
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + i, 97);
            /* fall through */
        case 8: case 9:
            i = (phase - 8) * 8 / 22;
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + i);
            /* fall through */
        case 6: case 7:
            i = (phase - 5) * -81 / 25;
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + i);
            break;
        default:
            DISABLE(132);
            DISABLE(180);
            DISABLE(204);
            DISABLE(228);
        }
        if (step <= 0) {
            DISABLE(156);
        } else {
            i = phase * 78 / 30;
            WORD(base, 172) = XY(35, -95);
            WORD(base, 176) = XY(35 + i, -95);
        }
        {
            uint8_t *lines = menu + 27088;
            for (i = count; i < old_count; i++)
                EGSDisplayDeletePoly(gTextCamera, lines + i * 24);
        }
        DISABLE(108);
    }
    return 1;
#undef DISABLE
#undef ENABLE
#undef ACTIVE
#undef ADD
#undef XY
#undef WORD
}

/* SF3 unit: i_animate_loading | iAnimateLoading */
#include <stdint.h>
#include <stddef.h>

/* iAnimateLoading: SYPHON.MAP name (SF2 0x8005DD48; SF2 order iAnimateLoading, iAnimateTitle). Steps the loading
 * screen's animate factor (+0x48) and, while it is still changing, animates the loading screen. The callee
 * 0x801643B0 lies past the TITLE overlay (org 0x80150950), like SF2's AnimateLoadingScreen 0x80160740; SF3's
 * AnimateTitleMode is called by iAnimateTitle 0x800626C0. Renamed from iAnimateTitle (main-a round 13). */
extern unsigned char iModifyAnimateFactor(unsigned char increase, int *factor);
extern unsigned char AnimateLoadingScreen(unsigned char increase, int factor);

unsigned char iAnimateLoading(char *animate, unsigned char increase)
{
    int result;
    if (iModifyAnimateFactor(increase, (int *)(animate + 0x48)))
        result = AnimateLoadingScreen(increase, *(int *)(animate + 0x48));
    else
        result = 0;
    return result;
}
/* SF3 unit: i_animate_title | iAnimateTitle */
#include <stdint.h>
#include <stddef.h>

/* iAnimateTitle: SYPHON.MAP name by position (follows iAnimateLoading, as in SF2). Steps the title screen's animate
 * factor (+76) and, while it is still changing, animates the title screen through whichever title overlay is loaded
 * (byte flag 0x80121B78 selects the alternate title overlay, see iSysStartState). The two overlay entry points are
 * guess names. */
extern unsigned char iModifyAnimateFactor(unsigned char increase, int *factor);
extern unsigned char AnimateTitleMode(unsigned char increase, int factor);
extern unsigned char AnimateAltTitleMode(unsigned char increase, int factor);
extern unsigned char sf_sys_alt_flag_80121B78[];

unsigned char iAnimateTitle(char *animate, unsigned char increase)
{
    unsigned char result;

    if (!iModifyAnimateFactor(increase, (int *)(animate + 76)))
        return 0;
    if (sf_sys_alt_flag_80121B78[0] == 0)
        result = AnimateTitleMode(increase, *(int *)(animate + 76));
    else
        result = AnimateAltTitleMode(increase, *(int *)(animate + 76));
    return result;
}
/* SF3 unit: i_animate_letterbox | iAnimateLetterbox */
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

    base = obj + 0xC60;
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
/* SF3 unit: interface_set_mode | InterfaceSetMode */
#include <stdint.h>

/* InterfaceSetMode: SF2 prototype SYPHON.MAP name. With no interface it sets the mode on every
 * active interface (the second one only follows modes 0-1 and 11-12, otherwise it is reset to 0)
 * and returns the first one's previous mode. Returns the previous mode (recovered.h declares it
 * void; callers ignore the result, so this file carries its own declarations). */
extern uint32_t gInterface[];

uint32_t InterfaceSetMode(uint32_t iface, uint32_t mode)
{
    uint32_t old;
    int i;

    if (iface == 0) {
        old = *(uint32_t *)(gInterface[0] + 100);
        for (i = 0; i < 2; i++) {
            if (gInterface[i]) {
                if (i == 0 || mode < 2 || mode - 11 < 2)
                    InterfaceSetMode(gInterface[i], mode);
                else
                    InterfaceSetMode(gInterface[i], 0);
            }
        }
    } else {
        if (mode != *(uint32_t *)(iface + 100)) {
            old = *(uint32_t *)(iface + 100);
            *(int32_t *)(iface + 108) = 1;
            *(int32_t *)(iface + 104) = 14;
            *(uint32_t *)(iface + 100) = mode;
            *(int32_t *)(iface + 704) = -1;
        } else {
            old = mode;
        }
    }
    return old;
}
/* SF3 unit: i_interface_set_scope_doodads | iInterfaceSetScopeDoodads */
#include "sf3/recovered.h"

/* iInterfaceSetScopeDoodads: SF2 SYPHON.MAP name (same SF3 position). Ported from SF2 main-a with the SF3 offsets (+248 camera, doodad words +4). Places the three sniper-scope zoom ticks on an arc inside the client
 * region: the arc angle follows the camera's current zoom between its two move values. */
void iInterfaceSetScopeDoodads(uint8_t *iface, int zoom)
{
    extern void CameraGetMoveValue(uint8_t *a, uint8_t *b, int c, uint8_t *out);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 32) + 32) + 248);
    uint8_t *mv;
    int w;
    int h;
    int angle = -398;
    int rx;
    int ry;
    int lo;
    int hi;
    int s;
    int c;
    int t;
    int rx2;
    int ry2;

    w = *(int *)(iface + 20) - *(int *)(iface + 12);
    if (w < 240) {
        rx = w / 2;
    } else {
        rx = 120;
    }
    h = *(int *)(iface + 24) - *(int *)(iface + 16);
    if (h < 180) {
        ry = h / 2;
    } else {
        ry = 90;
    }
    CameraGetMoveValue(*(uint8_t **)(cam + 164) + 156, *(uint8_t **)(cam + 164) + 188, *(int *)(*(uint8_t **)(cam + 164) + 4), cam + 168);
    mv = *(uint8_t **)(cam + 164);
    lo = *(int *)(cam + 176);
    CameraGetMoveValue(mv + 172, mv + 204, *(int *)(mv + 4), cam + 168);
    hi = *(int *)(cam + 176);
    angle = angle * (hi - zoom) / (hi - lo);

    t = angle - 170;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + 4988) = (uint16_t)((rx - 5) * c / 4096) | ((ry - 4) * s / 4096) << 16;
    t = angle - 181;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + 4992) = (uint16_t)((rx2 = rx - 10) * c / 4096) | ((ry2 = ry - 9) * s / 4096) << 16;
    t = angle - 159;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + 4996) = (uint16_t)(rx2 * c / 4096) | (ry2 * s / 4096) << 16;
}





/* SF3 unit: i_interface_set_binoculars_doodads | iInterfaceSetBinocularsDoodads */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_interface_set_binoculars_doodads.c with SF3 field offsets/constants (84->88); names from the SF2 SYPHON.MAP. */

void iInterfaceSetBinocularsDoodads(char *iface, int angle, int range)
{
    extern char sf_binoculars_format_8010a5f4[];
    extern int TextReplaceString(int, char *);
    char text[24];
    int string = *(int *)(iface + 0x58);
    if (string != -1) {
        angle = angle * 360 / 4096;
        if (angle < 0)
            angle += 360;
        sprintf(text, sf_binoculars_format_8010a5f4, angle, range);
        *(int *)(iface + 0x58) = TextReplaceString(string, text);
    }
}

/* SF3 unit: interface_set_sniper_doodads | InterfaceSetSniperDoodads */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_interface_set_sniper_doodads.c with SF3 offsets (224->248, 96->100); names from the SF2 SYPHON.MAP. */

void InterfaceSetSniperDoodads(uint8_t *iface)
{
    struct q { int v[4]; };
    extern void iInterfaceSetScopeDoodads(uint8_t *, int);
    extern void iInterfaceSetBinocularsDoodads(uint8_t *, int, int);
    struct q pos;
    int zoom;
    uint8_t *cam;
    int y;

    pos = *(struct q *)(*(uint8_t **)(*(uint8_t **)(iface + 32) + 248) + 64);
    cam = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 32) + 32) + 248) + 164);
    y = pos.v[1];
    if (*(int *)(cam + 4) == 0) {
        zoom = *(int *)(cam + 12);
    } else {
        *(struct q *)&zoom = *(struct q *)(cam + 12);
    }
    switch (*(int *)(iface + 100)) {
    case 4:
        iInterfaceSetScopeDoodads(iface, zoom);
        break;
    case 6:
        iInterfaceSetBinocularsDoodads(iface, y, 0xa6f99 / (zoom * zoom));
        break;
    }
}

/* SF3 unit: sf_func_80063224 | sf_func_80063224 */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* sf_func_80063224: no MAP name (SF3-only routine; its only caller is InterfaceUpdate for interface mode 5; main-a's
 * guess iInterfaceModeFiveUpdate). Re-tints the 18-sprite interface strip at +3516 (24-byte sprites, colour word +12)
 * to 0x404DAEFF when its first sprite differs, then slides the strip halves (sprites 0-4 by +delta, 5-9 by -delta) and
 * six edge coordinates under +3168, where delta = clamp(0, half - 5, half + 5) - half and half = (int16)(+3532 -
 * +3700) / 2. Fresh C from the disassembly (gcc-2.7.2-psx); the upper clamp is the sign-mask form x & (x >> 31). Field
 * names are authored. */

/* 24-byte interface strip sprite: colour word at +12, two x coordinates at +16 and +20. */
typedef struct SfStripSprite { int32_t pad0[3]; uint32_t color; int16_t x0, pad1, x1, pad2; } SfStripSprite;

void InterfaceUpdateMode5Strip(uint8_t *iface)
{
    uint32_t color = 0x404DAEFF;
    uint8_t *edges = iface + 3168;
    int16_t diff = *(int32_t *)(iface + 3532) - *(int32_t *)(iface + 3700);
    int32_t half = diff / 2;
    int32_t delta;
    int32_t pos;
    SfStripSprite *spr = (SfStripSprite *)(iface + 3516);
    int32_t i;

    /* MIN(half + 5, 0) as a sign mask, then clamped below at half - 5 */
    delta = (half + 5) & ((half + 5) >> 31);
    pos = delta;
    if (pos < half - 5)
        pos = half - 5;
    delta = pos - half;
    if (spr[0].color != color) {
        for (i = 17; i >= 0; i--)
            spr[i].color = color;
    }
    if (delta != 0) {
        for (i = 0; i < 5; i++) {
            spr[i].x0 += delta;
            spr[i].x1 += delta;
        }
        for (i = 5; i < 10; i++) {
            spr[i].x0 -= delta;
            spr[i].x1 -= delta;
        }
        *(int16_t *)(edges + 272) += delta;
        *(int16_t *)(edges + 296) -= delta;
        *(int16_t *)(edges + 316) += delta;
        *(int16_t *)(edges + 320) += delta;
        *(int16_t *)(edges + 340) -= delta;
        *(int16_t *)(edges + 344) -= delta;
    }
}

/* SF3 unit: interface_do_scope | iInterfaceDoScope */
/* iInterfaceDoScope (SF3 US 0x80063358, 1,156 B): sniper scope HUD - zoom-mode label text and the scope reticle line endpoints.
 * Name: SF2 iInterfaceDoScope (sf2_interface_do_scope.c); SF3 iInterfaceSetScopeDoodads already links iInterfaceDoScope at 0x80063358.
 * Forced (orchestrator ruling, publisher r10): the y coordinate temporary reused as constant holder and the w2/h2 copies (see FORCED comments). */
#include <stdint.h>

typedef struct ScPlayer { uint8_t pad000[548]; uint32_t buttons; uint8_t pad228[8]; int16_t objectIndex; } ScPlayer;
typedef struct ScText { uint8_t pad000[340]; int32_t text; uint8_t hint; } ScText;
extern uint8_t **gGobjArray;
extern uint8_t gMultiPlayerFlag;
extern char *D_8013C36C[];
extern int32_t D_80117478[];
extern int sprintf(char *buf, const char *fmt, ...);
extern int32_t TextIsStringShowing(int32_t id);
extern int32_t TextReplaceString(int32_t id, char *s);
extern int32_t TextAddString(int32_t window, char *s, int32_t duration, void *arg);
extern void TextChangeStringDuration(int32_t id, int32_t duration);
extern int32_t iModifyTargetAnimateFactor(uint8_t *hud, int32_t direction);
extern int32_t rsin(int32_t a);
extern int32_t rcos(int32_t a);

static inline void ScCorners(uint32_t *p, int32_t x, int32_t y)
{
    p[0] = (x & 0xffff) | (y << 16);
    p[6] = (x & 0xffff) | (-y << 16);
    p[12] = (-x & 0xffff) | (y << 16);
    p[18] = (-x & 0xffff) | (-y << 16);
}

void iInterfaceDoScope(uint8_t *hud)
{
    ScPlayer *player;
    int32_t index;
    uint32_t buttons;
    uint8_t *object;
    ScText *scope;
    char *message;
    int32_t direction;
    int32_t factor;
    char label[64];

    message = 0;
    player = *(ScPlayer **)(hud + 32);
    index = player->objectIndex;
    object = gGobjArray[index];
    buttons = player->buttons;
    scope = (ScText *)(hud + 2604);
    if (index >= 0 && (object[38] == 2 || gMultiPlayerFlag)) {
        if (buttons & 1) {
            if (hud[2948] != 1) {
                hud[2948] = 1;
                message = D_8013C36C[1];
            }
        } else if (buttons & 0x8000) {
            if (hud[2948] != 5) {
                hud[2948] = 5;
                message = D_8013C36C[5];
            }
        } else if (buttons & 0x104) {
            if (hud[2948] != 3) {
                hud[2948] = 3;
                message = D_8013C36C[4];
            }
        } else if (buttons & 0x6000) {
            if (hud[2948] != 2) {
                hud[2948] = 2;
                message = D_8013C36C[2];
            }
        } else if (hud[2948] != 4) {
            hud[2948] = 4;
            message = D_8013C36C[3];
        }
        direction = 1;
    } else {
        direction = -1;
    }
    if (message) {
        sprintf(label, D_8013C36C[0], message);
        if (TextIsStringShowing(scope->text))
            scope->text = TextReplaceString(scope->text, label);
        else
            scope->text = TextAddString(D_80117478[*(int32_t *)hud], label, 20, 0);
    } else if (TextIsStringShowing(scope->text)) {
        if (buttons)
            TextChangeStringDuration(scope->text, 20);
    } else {
        scope->text = -1;
        scope->hint = 0;
    }
    factor = *(int32_t *)(hud + 88);
    if (factor != iModifyTargetAnimateFactor(hud, direction)) {
        factor = *(int32_t *)(hud + 88);
        if (factor >= 0) {
            int32_t sine, cosine, angle, w, h, x, y, w2, h2;
            uint8_t *lines = hud + 3276;

            sine = rsin(512);
            cosine = rcos(512);
            angle = 512;
            w = 7;
            h = 6;
            x = cosine * w / 4096;
            y = sine * h / 4096;
            ScCorners((uint32_t *)(lines + 16), x, y);
            x = sine * w / 4096;
            y = cosine * h / 4096;
            ScCorners((uint32_t *)(lines + 112), x, y);
            x = 4 - factor;
            /* FORCED: the y coordinate temporary reused to hold the unrelated divisor 4 (and below the multiplier 10) for retail's div/mult by register and its t0/a3 allocation; a literal or separate variables do not match. */
            y = 4;
            if (x < 4)
                angle = (x << 9) / y;
            sine = rsin(angle);
            cosine = rcos(angle);
            y = 10;
            x = 20 - (factor << 3) / 4;
            y = 20 - factor * y / 4;
            /* FORCED: w2/h2 copies exist only because x/y are reused above. */
            w2 = x;
            h2 = y;
            x = cosine * w2 / 4096;
            y = sine * h2 / 4096;
            ScCorners((uint32_t *)(lines + 20), x, y);
            x = sine * w2 / 4096;
            y = cosine * h2 / 4096;
            ScCorners((uint32_t *)(lines + 116), x, y);
        }
    }
}
