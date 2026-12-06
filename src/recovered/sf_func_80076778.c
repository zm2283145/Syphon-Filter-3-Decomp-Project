/* SF3 MAIN 0x80076778: ported from SF2 src/recovered/sf2_sweep_round12.c (sf_func_80074288) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_80114C98->D_80117A00, gHwayTexture_8011468C->gHwayTexture_801173E4. */
#include "sf2/recovered.h"

/* sf_func_80076778: Sets up the highway texture sprite page and transparency. */
void sf_func_80076778(uint8_t *arg0, int32_t arg1)
{
    typedef struct { uint8_t pad[8]; uint8_t trans; uint8_t tex; uint8_t pad2[2]; } Entry;
    typedef struct { uint8_t pad[0xC]; int32_t flags; int16_t x, y; uint16_t w, h; uint8_t pad2[4]; uint16_t u, v; uint8_t pad3[0xC]; } Tex;
    typedef struct { int32_t code; uint8_t pad[4]; uint16_t w, h; int16_t tpage; uint8_t pad2; uint8_t v; uint16_t a, b; uint8_t pad3[4]; int16_t cx, cy; } Spr;
    extern Entry D_80117A00[];
    extern Tex *gHwayTexture_801173E4;
    Entry *ent = &D_80117A00[arg1];
    Spr *s = (Spr *)(arg0 + 0x30);
    Tex *t;
    int32_t mode, shift, tp, x;

    EGSTextureSetSpriteTransparency(s, ent->trans);
    t = &gHwayTexture_801173E4[ent->tex];
    mode = t->flags & 3;
    shift = 2 - mode;
    tp = GetTPage(mode, 0, t->x, t->y) & 0x1F;
    if (tp < 0x10) {
        arg0[0x3E] = (t->x - (tp << 6)) << shift;
    } else {
        arg0[0x3E] = (t->x - ((tp - 0x10) << 6)) << shift;
    }
    s->v = t->y;
    s->tpage = tp;
    s->w = t->w << shift;
    s->h = t->h;
    s->cx = s->w >> 1;
    s->cy = s->h >> 1;
    s->a = t->u;
    s->b = t->v;
    s->code |= 0x80000000 | (mode << 24);
}
