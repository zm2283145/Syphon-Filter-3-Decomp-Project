/* Localized PAL version of regional/src/pal/sf_func_8006089c.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* PAL adaptation of src/recovered/sf_func_8006089c.c. Address notes below refer to US. */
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
int32_t sf_func_8006089C(uint8_t *iface, uint8_t show)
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
    uint8_t *base = iface + (3168 + PAL_HUD_SHIFT);
    uint8_t *view;
    /* FORCED: level * 16 is held in the register-bound local l16 ($12/t4, 1 register hint) and kept live by one
     * empty asm statement after the clamps (1 empty asm), so the two divide high-part temporaries take t2/t3 and
     * the shared level*16 takes t4 as in retail. Best natural result: 8/245 words (only the t2/t3/t4 numbering,
     * ~30 forms in rounds 12-13). */
    register int32_t l16 asm("t4");
    int32_t i, level, w, h, ax, ay, bx, by, cx, cy;

    if (WORD(iface, 56) < 0 && WORD(iface, (3276 + PAL_HUD_SHIFT)))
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
        WORD(base, 124) = XY(0, 127);
        WORD(base, 148) = XY(0, -127);
        WORD(base, 268) = XY(192, 0);
        WORD(base, 292) = XY(-192, 0);
    } else if (level < 0 && !show) {
        *(uint16_t *)(view + 6) &= ~0x20;
        iInterfaceHUDColor(iface, 0x503028, 0xe77e6b, 0xd0d0d0);
        iDeleteDoodads(iface);
    }
    w = 127 - level * 127 / 12;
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
