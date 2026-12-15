/* Localized PAL version of src/recovered/i_draw_target_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDrawTargetCursor: SYPHON.MAP name (SF2 claude/sf2-match-main 8531ddb twin, sf2_claude_main_r28.c, opcode shape
 * identical; SF3 shifts: cursor prims at iface +3276 (SF2 +3272), lock value +88 (SF2 +84), camera pointer +0xF8 (SF2
 * +0xE0); claude match-main round 10). Draws the target-lock cursor: shifts the cursor trail lines (prims 35..20 take
 * prims[i-8] xy pair with z + 4; prims 20..12 likewise when trailing, else parked at (1024,1024)), then for an on-
 * screen target with a valid lock value (+88) sizes the reticle from the camera's +4 halfword * 60 / depth (at least
 * 4) scaled by the lock value, writes the twelve LINE_F2 segments of the cross, the inner bars and the corner brackets
 * around the screen point, and gives each a random green colour (code 0x40, flag bit 2 set) and depth (depth >> 3) -
 * 10 (at least 1); off screen all twelve are parked at (1024,1024). Fresh C from the disassembly. Keys: the screen xy
 * pack is (uint16)x | ((uint16)y << 16) so plain coordinates load as lhu; one working variable is reused for the
 * successive sizes (division result, scaled size, half-size product) with the clamp and the previous size kept in
 * their own variables, which gives retail's copies; the depth clamp is a self-assignment ternary. */
void iDrawTargetCursor(uint8_t *iface, int32_t *pos, int32_t trail)
{
    typedef struct SfTcPrim { uint32_t tag; uint16_t z; uint8_t pad06[6]; uint32_t col; uint32_t xy0, xy1; } SfTcPrim;
#define XY(x, y) ((uint16_t)(x) | ((uint16_t)(y) << 16))
    SfTcPrim *prims = (SfTcPrim *)(iface + (3276 + PAL_HUD_SHIFT));
    int32_t i;
    int32_t s;
    int32_t m;
    int32_t t;
    int32_t h;
    int32_t w;
    int32_t k;
    int32_t size;
    int32_t r;

    for (i = 35; i >= 20; i--) {
        prims[i].xy0 = prims[i - 8].xy0;
        prims[i].xy1 = prims[i - 8].xy1;
        prims[i].z = prims[i - 8].z + 4;
    }
    if (trail) {
        for (i = 20; i >= 12; i--) {
            prims[i].xy0 = prims[i - 8].xy0;
            prims[i].xy1 = prims[i - 8].xy1;
            prims[i].z = prims[i - 8].z + 4;
        }
    } else {
        for (i = 20; i >= 12; i--) {
            prims[i].xy1 = 0x04000400;
            prims[i].xy0 = 0x04000400;
        }
    }
    if (pos[2] > 0 && (k = *(int32_t *)(iface + 88)) >= 0) {
        s = *(uint16_t *)(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 248) + 4) * 60 / pos[2];
        m = s;
        if (m < 4)
            m = 4;
        s = m * k / 4;
        h = s / 2;
        t = s;
        s = s * k / 4;
        prims[0].xy0 = XY(pos[0] - s * 2, pos[1]);
        prims[0].xy1 = XY(pos[0] - s, pos[1]);
        prims[1].xy0 = XY(pos[0] + s, pos[1]);
        prims[1].xy1 = XY(pos[0] + s * 2, pos[1]);
        prims[2].xy0 = XY(pos[0], pos[1] - t);
        prims[2].xy1 = XY(pos[0], pos[1] - h);
        prims[3].xy0 = XY(pos[0], pos[1] + h);
        prims[3].xy1 = XY(pos[0], pos[1] + t);
        w = s / 3;
        prims[4].xy0 = XY(pos[0] - w, pos[1] - h);
        prims[4].xy1 = XY(pos[0] + w, pos[1] - h);
        prims[5].xy0 = XY(pos[0] - w, pos[1] + h);
        prims[5].xy1 = XY(pos[0] + w, pos[1] + h);
        w = s - w;
        prims[6].xy0 = XY(pos[0] - s, pos[1] - h);
        prims[6].xy1 = XY(pos[0] - s, pos[1] + h);
        prims[7].xy0 = XY(pos[0] + s, pos[1] - h);
        prims[7].xy1 = XY(pos[0] + s, pos[1] + h);
        prims[8].xy0 = XY(pos[0] - s, pos[1] - h);
        prims[8].xy1 = XY(pos[0] - w, pos[1] - h);
        prims[9].xy0 = XY(pos[0] - s, pos[1] + h);
        prims[9].xy1 = XY(pos[0] - w, pos[1] + h);
        prims[10].xy0 = XY(pos[0] + s, pos[1] - h);
        prims[10].xy1 = XY(pos[0] + w, pos[1] - h);
        prims[11].xy0 = XY(pos[0] + s, pos[1] + h);
        prims[11].xy1 = XY(pos[0] + w, pos[1] + h);
        size = (pos[2] >> 3) - 10;
        size = size <= 0 ? 1 : size;
        for (i = 0; i < 12; i++) {
            r = rand() & 31;
            prims[i].col = ((r + 16) << 16) | ((r | 0xE0) << 8) | (r + 16) | 0x40000000;
            prims[i].z = size;
            ((uint8_t *)&prims[i].col)[3] |= 2;
        }
    } else {
        for (i = 0; i < 12; i++) {
            prims[i].xy1 = 0x04000400;
            prims[i].xy0 = 0x04000400;
        }
    }
#undef XY
}
