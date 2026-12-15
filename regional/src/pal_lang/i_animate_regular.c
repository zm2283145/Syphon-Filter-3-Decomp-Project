/* Localized PAL version of src/recovered/i_animate_regular.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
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
    lines = iface + (3168 + PAL_HUD_SHIFT);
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
        iCreateLines(iface + (3180 + PAL_HUD_SHIFT), 4, UWORD(iface, (3168 + PAL_HUD_SHIFT)), 1, *(uint8_t **)(iface + 28));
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
    center = UWORD(iface, (744 + PAL_HUD_SHIFT));
    box = (SfRgBox *)(iface + (2320 + PAL_HUD_SHIFT));
    tri = (SfRgTri *)(iface + (2384 + PAL_HUD_SHIFT));
    /* FORCED: w/h reused for each stage (dx/dy, then ix/iy, then w = arm) as in SF1's twin - separate variables tie dy/iy to the division temporaries */
    w = step * 2;
    h = step * 20 / 12;
    box[0].xy[0] = AddXY(center, XY(-w, -h));
    box[0].xy[1] = AddXY(center, XY(w, -h));
    box[0].xy[2] = AddXY(center, XY(-w, h));
    box[0].xy[3] = AddXY(center, XY(w, h));
    tri->xy1 = AddXY(center, XY(-w, -h));
    tri->xy2 = AddXY(center, XY(w, -h));
    line = (SfRgLine *)(iface + (2420 + PAL_HUD_SHIFT));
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
    if (WORD(iface, (3144 + PAL_HUD_SHIFT)) != -1)
        iInterfaceCountdownPlace(iface, iface + (2952 + PAL_HUD_SHIFT));
    return 1;
}
