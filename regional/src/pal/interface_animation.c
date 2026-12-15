/* SF3 unit: sf_func_8006089c | sf_func_8006089C */
#include "sf3/main_names.h"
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

/* SF3 unit: i_animate_menu | iAnimateMenu */
/* PAL adaptation of src/recovered/i_animate_menu.c. Address notes below refer to US. */
#define PAL_MENU_SHIFT 0x28c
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
            InterfaceSetupBorder(30, D_8010D1AC, menu + (22960 + PAL_MENU_SHIFT), menu + (24400 + PAL_MENU_SHIFT), menu + (0x1e6b0 + PAL_MENU_SHIFT));
            WORD(menu, (22976 + PAL_MENU_SHIFT)) = XY(40, -80);
            WORD(menu, (22992 + PAL_MENU_SHIFT)) = XY(44, -86);
            InterfaceSetupGrid(menu + (25840 + PAL_MENU_SHIFT), 16, 18, -161, 40, -99, 92, 11, 9);
            InterfaceSetupGrid(menu + (26656 + PAL_MENU_SHIFT), 10, 8, 39, 160, -89, -3, 5, 8);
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
    InterfaceAnimateBorder(step, 30, (uint32_t *)(menu + (22960 + PAL_MENU_SHIFT)), (uint32_t *)(menu + (24400 + PAL_MENU_SHIFT)));
    InterfaceAnimateGrid(step, 16, 18, (uint32_t *)(menu + (25840 + PAL_MENU_SHIFT)));
    InterfaceAnimateGrid(step, 10, 8, (uint32_t *)(menu + (26656 + PAL_MENU_SHIFT)));
    line = menu + (25072 + PAL_MENU_SHIFT);
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    line = menu + (25192 + PAL_MENU_SHIFT);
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
        line = menu + (27088 + PAL_MENU_SHIFT);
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
            uint8_t *lines = menu + (27088 + PAL_MENU_SHIFT);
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

