/* Localized PAL version of src/recovered/sf_func_80063224.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* sf_func_80063224: no MAP name (SF3-only routine; its only caller is InterfaceUpdate for interface mode 5; main-a's
 * guess iInterfaceModeFiveUpdate). Re-tints the 18-sprite interface strip at +3516 (24-byte sprites, colour word +12)
 * to 0x404DAEFF when its first sprite differs, then slides the strip halves (sprites 0-4 by +delta, 5-9 by -delta) and
 * six edge coordinates under +3168, where delta = clamp(0, half - 5, half + 5) - half and half = (int16)(+3532 -
 * +3700) / 2. Fresh C from the disassembly (gcc-2.7.2-psx); the upper clamp is the sign-mask form x & (x >> 31). Field
 * names are authored. */

/* 24-byte interface strip sprite: colour word at +12, two x coordinates at +16 and +20. */
typedef struct SfStripSprite { int32_t pad0[3]; uint32_t color; int16_t x0, pad1, x1, pad2; } SfStripSprite;

void sf_func_80063224(uint8_t *iface)
{
    uint32_t color = 0x404DAEFF;
    uint8_t *edges = iface + (3168 + PAL_HUD_SHIFT);
    int16_t diff = *(int32_t *)(iface + (3532 + PAL_HUD_SHIFT)) - *(int32_t *)(iface + (3700 + PAL_HUD_SHIFT));
    int32_t half = diff / 2;
    int32_t delta;
    int32_t pos;
    SfStripSprite *spr = (SfStripSprite *)(iface + (3516 + PAL_HUD_SHIFT));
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
