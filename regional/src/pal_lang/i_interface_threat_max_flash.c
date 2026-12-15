/* Localized PAL version of src/recovered/i_interface_threat_max_flash.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* SF3 MAIN 0x80059730 (960 bytes). iInterfaceThreatMaxFlash: SF2 prototype SYPHON.MAP name. Port of SF2
 * claude/sf2-match-main 548ca03 iInterfaceThreatMaxFlash (src/recovered/sf2_claude_main_r18.c, SF2 0x800581DC, 960
 * bytes, opcode shape 1.000); SF3 layout shifts only: threat records at interface +0x2EC and the interface anchor at
 * +0x2E8 (SF2 +0x2E8/+0x2E4; interface +4 from +0x64). builds the max-threat flash arrow of marker i: adds its POLY_G4
 * (+0x28) to the display list if needed, takes the direction ratan2(y, x) and for the two edge angles (+/-0xAA)
 * projects rsin/rcos onto the 48x40 interface box (edge-aligned cases, else the nearer edge by |0x18000/cos| vs
 * |0x14000/sin| with 31/4096 scaling), picks the apex (midpoint when the edges share an axis, else the larger
 * component per axis) and writes the four corners relative to the interface anchor (+0x2E4) through the nested inline
 * packed XY add, colour 0x38400040 / 0xFF and the semi-transparency bit. Fresh C */
void iInterfaceThreatMaxFlash(uint8_t *iface, int32_t i, int32_t x, int32_t y)
{
    typedef struct SfFlashPt { int16_t x, y; } SfFlashPt;
    extern int ratan2(int y, int x);
    extern int rsin(int a);
    extern int rcos(int a);
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    SfFlashPt pts[3];
    uint8_t *t;
    uint32_t *poly;
    int32_t ang;
    int32_t a;
    int32_t s;
    int32_t c;
    int32_t base;
    int32_t k;

    t = iface + ((i << 7) + (0x2EC + PAL_HUD_SHIFT));
    ang = ratan2(y, x);
    poly = (uint32_t *)(t + 0x28);
    if (poly[0] == 0)
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1c), (uint8_t *)poly);
    for (k = 0; k < 2; k++) {
        if (k != 0)
            a = ang - 0xaa;
        else
            a = ang + 0xaa;
        s = rsin(a);
        c = rcos(a);
        if (s == 0) {
            pts[k].y = 0;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else if (c == 0) {
            pts[k].x = 0;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        } else if (__builtin_abs(0x18000 / c) < __builtin_abs(0x14000 / s)) {
            pts[k].y = s * 31 / 4096;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else {
            pts[k].x = c * 31 / 4096;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        }
    }
    if (pts[0].x == pts[1].x || pts[0].y == pts[1].y) {
        pts[2].x = (pts[0].x + pts[1].x) / 2;
        pts[2].y = (pts[0].y + pts[1].y) / 2;
    } else {
        if (__builtin_abs(pts[0].x) < __builtin_abs(pts[1].x))
            pts[2].x = pts[1].x;
        else
            pts[2].x = pts[0].x;
        if (__builtin_abs(pts[0].y) < __builtin_abs(pts[1].y))
            pts[2].y = pts[1].y;
        else
            pts[2].y = pts[0].y;
    }
    base = *(int32_t *)(iface + (0x2e8 + PAL_HUD_SHIFT));
    poly[4] = base;
    poly[6] = XYAdd(base, (uint16_t)pts[0].x | ((uint16_t)pts[0].y << 16));
    poly[8] = XYAdd(base, (uint16_t)pts[1].x | ((uint16_t)pts[1].y << 16));
    poly[10] = XYAdd(base, (uint16_t)pts[2].x | ((uint16_t)pts[2].y << 16));
    poly[3] = 0x38400040;
    poly[5] = 0xff;
    poly[7] = 0xff;
    poly[9] = 0xff;
    ((uint8_t *)poly)[0xf] |= 2;
}
