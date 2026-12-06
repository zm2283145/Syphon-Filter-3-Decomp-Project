#include "sf3/recovered.h"

/* SF3 MAIN 0x80012B88 (372 bytes). EGSDisplayBuildPoly4FT: SF2 prototype SYPHON.MAP name (opcode-shape 1.000, 372 B);
 * SF1 retail twin 0x800C7D8C (340 B, shape 0.843). Built from the SF1 Claude match-main round-4 form (SF1
 * src/recovered/claude_main_r4.c, 2026-12-06): builds a textured POLY_FT4 packet (length 9, code 0x2C) from four
 * packed xy words, a colour and a texture record: tpage via GetTPage, u/v from the texture position in its page
 * (scaled by the 4/8/16-bit mode), the CLUT word and the far texture corner. SF3 additions: packet header halfwords +4
 * = 0 / +6 = 4 and the semi-transparency bit (code |= 2) unless the blend mode is 4. KEY: the packet as a typed struct
 * parameter and the shift initialisation before the colour store (this places the stack-argument loads as retail
 * does). Texture field names are guesses. Whole function rebuilds byte-exact. */

typedef struct SfFt4 {
    int16_t h0, h2;
    int16_t h4, h6;
    uint32_t len;
    uint32_t code;
    uint32_t xy0;
    uint8_t u0;
    uint8_t v0;
    uint16_t clut;
    uint32_t xy1;
    uint8_t u1;
    uint8_t v1;
    uint16_t tpage;
    uint32_t xy2;
    uint8_t u2;
    uint8_t v2;
    uint16_t pad26;
    uint32_t xy3;
    uint8_t u3;
    uint8_t v3;
    uint16_t pad2E;
} SfFt4;
typedef struct SfFtTex {
    uint8_t pad00[12];
    uint32_t pmode;
    int16_t px;
    int16_t py;
    uint16_t pw;
    uint16_t ph;
    uint8_t pad18[4];
    uint16_t cx;
    uint16_t cy;
} SfFtTex;

void EGSDisplayBuildPoly4FT(SfFt4 *p, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t color, uint8_t *texture, int32_t abr)
{
    SfFtTex *tex = (SfFtTex *)texture;
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t py;
    int32_t w;
    int32_t h;
    int32_t uEnd;
    int32_t vEnd;
    int32_t u;
    int32_t v;

    p->len = 0x09000000;
    p->h4 = 0;
    p->h6 = 4;
    shift = 0;
    p->code = color | 0x2C000000;
    if (abr != 4) {
        ((uint8_t *)p)[15] |= 2;
    }
    p->xy0 = xy0;
    p->xy1 = xy1;
    p->xy2 = xy2;
    p->xy3 = xy3;
    mode = tex->pmode & 3;
    if (mode == 0) {
        shift = 2;
    } else if (mode == 1) {
        shift = 1;
    }
    tpage = (uint16_t)GetTPage(mode, abr, tex->px, tex->py);
    if (tpage < 16) {
        u = (tex->px - (tpage << 6)) << shift;
    } else {
        u = (tex->px - ((tpage - 16) << 6)) << shift;
    }
    py = tex->py;
    if (py < 0x100) {
        v = py;
    } else {
        v = py - 0x100;
    }
    w = (tex->pw << shift) - 1;
    h = tex->ph - 1;
    p->u0 = u;
    p->v0 = v;
    p->clut = (tex->cy << 6) | ((tex->cx >> 4) & 0x3F);
    p->v1 = v;
    p->tpage = tpage;
    p->u2 = u;
    uEnd = u + w;
    vEnd = v + h;
    p->u1 = uEnd;
    p->v2 = vEnd;
    p->u3 = uEnd;
    p->v3 = vEnd;
}
