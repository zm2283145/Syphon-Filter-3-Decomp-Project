#include "sf3/recovered.h"

/* SF3 MAIN 0x80074C74 (680 bytes). particleGlassTexture: SF2 prototype SYPHON.MAP name (opcode-shape 1.000, 680 B);
 * SF1 retail twin 0x80051E08 (680 B, opcode shape 1.000). Port of the SF1 Claude match-main round-4 form
 * (D:/Claude/SF1 claude-match-main src/recovered/claude_main_r4.c, 2026-12-06): maps three glass-pane vertices to u/v
 * inside the current glass texture (tpage, CLUT, VRAM origin and size, pane origin and extent) and stores CLUT and
 * tpage. SF3 adaptation: the ten glass-texture halfwords are packed (gtVRamTP..D_80122508, stride 2; SF1 stride 4).
 * Whole function rebuilds byte-exact. */

void particleGlassTexture(uint8_t *polyPtr, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    typedef struct SfGtUV {
        uint8_t u;
        uint8_t v;
        uint16_t attr;
    } SfGtUV;
    typedef struct SfGtPoly {
        uint8_t pad00[20];
        SfGtUV uv0;
        uint8_t pad18[4];
        SfGtUV uv1;
        uint8_t pad20[4];
        SfGtUV uv2;
    } SfGtPoly;
    extern int16_t gtVRamTP;
    extern int16_t gtCLUT;
    extern int16_t gtVRamX;
    extern int16_t gtVRamY;
    extern int16_t gtVRamW;
    extern int16_t gtVRamH;
    extern int16_t D_80122502;
    extern int16_t D_80122504;
    extern int16_t D_80122506;
    extern int16_t D_80122508;
#define poly ((SfGtPoly *)polyPtr)
    SfGtUV *uv;
    int32_t page;
    int32_t u;
    int32_t v;

    u = gtVRamX + (x0 - D_80122502) * gtVRamW / D_80122506;
    v = gtVRamY + gtVRamH - (y0 - D_80122504) * gtVRamH / D_80122508;
    uv = &poly->uv0;
    page = gtVRamTP & 0x1F;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtCLUT;
    u = gtVRamX + (x1 - D_80122502) * gtVRamW / D_80122506;
    v = gtVRamY + gtVRamH - (y1 - D_80122504) * gtVRamH / D_80122508;
    uv = &poly->uv1;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = gtVRamTP;
    u = gtVRamX + (x2 - D_80122502) * gtVRamW / D_80122506;
    v = gtVRamY + gtVRamH - (y2 - D_80122504) * gtVRamH / D_80122508;
    uv = &poly->uv2;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
#undef poly
}
