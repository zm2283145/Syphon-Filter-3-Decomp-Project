/* PAL adaptation of src/recovered/sf_func_800150a0.c. Address notes below refer to US. */
/* sf_func_800150A0 (SF3 US 0x800150A0, 524 bytes; no SF1/SF2 name found - address name).
 * Flash-box helper: takes the current display area D_80121A14, clamps the two signed sizes at D_80121E68[1]/[2]
 * to >= 0 and to at most 80 x 40, centres a (2*w) x (2*h) rectangle on the 384 x 255 screen (moved to the other
 * buffer half when D_80121A10 == 0), clears it, installs it as the draw area on both display buffers' OTs
 * (DrawOTag + DrawSync each), and on frames 8..15 of every 16 draws a small 4x4 red TILE (code 0x60) at (-2,-2).
 * Fresh SF3 C (claude match-main round 24). Names of locals and structs are guesses.
 * FORCED MATCH (5 constructs, marked FORCED below and listed in the manifest row's forced_match):
 * empty asm barrier on x after 'x = w' (cse must not treat x as w, or w * 2 is reused from x << 1),
 * empty asm barrier on h after 'y = h' (same for h * 2; it also moves global-alloc priority so h gets a1),
 * x reused as the copy for the y minimum ('x = y', retail 'move v1,a2'), x copied from w only to be overwritten
 * by x << 1, and a register hint on x ($3). Natural best: 508 bytes (r22 ea1), not matching. */
#include "sf3/recovered.h"

typedef struct { uint32_t tag; uint32_t code[2]; } SfDrArea;
typedef struct { uint32_t tag; uint8_t r0, g0, b0, code; int16_t x0, y0, w, h; } SfTile;
typedef struct { uint32_t pad0; uint32_t *ot; } SfDispBuf;

void sf_func_800150A0(void)
{
    extern SfDispBuf *D_80121A08, *D_80121A0C;
    extern int32_t D_80121A10;
    extern SfRectangleView D_80121A14;
    extern int16_t D_80121E68[];
    extern int32_t gDisplayFrameCounter;
    extern void EGSDisplayPatchOTPrimitives(uint32_t *ot);
    extern void SetDrawArea(SfDrArea *p, SfRectangleView *r);
    extern void DrawOTag(void *ot);
    extern void DrawPrim(void *p);
    SfDrArea area0;
    SfDrArea area1;
    SfRectangleView rect;
    SfTile tile;
    SfDispBuf *buf;
    uint32_t *ot;
    register int32_t x asm("$3"); /* FORCED: register hint (x keeps v1 against y) */
    int32_t y, w, h;

    rect = D_80121A14;
    buf = D_80121A08;
    ot = buf->ot + 400;
    x = D_80121E68[1];
    if (x < 0)
        x = 0;
    y = D_80121E68[2];
    if (y < 0)
        y = 0;
    *((uint8_t *)&tile.tag + 3) = 3;
    tile.code = 0x60;
    tile.r0 = 100;
    tile.g0 = 0;
    tile.b0 = 0;
    tile.x0 = -2;
    tile.y0 = -2;
    tile.w = 4;
    tile.h = 4;
    w = 80;
    if (x < 80)
        w = x;
    x = y; /* FORCED: x reused as the copy the y minimum is taken on (retail 'move v1,a2') */
    h = 40;
    if (x < 40)
        h = x;
    x = w; /* FORCED: copy made only to be overwritten by x << 1 below */
    __asm__("" : "=r"(x) : "0"(x)); /* FORCED: empty asm barrier - w * 2 is recomputed, not taken from x */
    if (x != 0) {
        y = h;
        __asm__("" : "=r"(h) : "0"(h)); /* FORCED: empty asm barrier - h * 2 recomputed; h outranks y (a1) */
        if (y != 0) {
            x <<= 1;
            rect.x = (384 - x) >> 1;
            rect.y = (255 - y * 2) >> 1;
            rect.width = w * 2;
            rect.height = h * 2;
            EGSDisplayPatchOTPrimitives(ot);
            if (D_80121A10 == 0)
                rect.y += 255;
            ClearImage(&rect, 0, 0, 0);
            SetDrawArea(&area0, &rect);
            SetDrawArea(&area1, &rect);
            DrawSync(0);
            /* FORCED (publisher r10): buf->ot + 400 re-derived while ot holds it; AddPrim(ot, ..) / DrawOTag(ot) is not exact. */
            AddPrim(buf->ot + 400, (uint32_t *)&area0);
            DrawOTag(buf->ot + 400);
            DrawSync(0);
            AddPrim(D_80121A0C->ot + 1, (uint32_t *)&area1);
            DrawOTag(D_80121A0C->ot + 1);
            DrawSync(0);
            if ((gDisplayFrameCounter & 15) >= 8)
                DrawPrim(&tile);
            DrawSync(0);
        }
    }
}
