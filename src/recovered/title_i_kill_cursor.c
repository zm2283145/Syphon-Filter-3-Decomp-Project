/* SF3 TITLE +0xCB0: ported from SF2 src/recovered/title_overlay_sf3_title2.c (iKillCursor) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* iKillCursor: SYPHON.MAP name; it sits 0x32C after iSetSelection in both the prototype
 * (0x801513B4) and retail (TITLE.OVL +0x16B8). Clears selection rectangle `index`, retargets it
 * with iSetSelection and steps it once with iRunSelection (prototype 0x80151164, same delta).
 * Ported from the SF3 decomp's TITLE2 source. */
void iKillCursor(int32_t index)
{
    typedef struct SfTitleSelRect {
        int16_t c[4];
    } SfTitleSelRect;
    typedef struct SfTitleSelection {
        SfTitleSelRect current[2];
        SfTitleSelRect target[2];
        SfTitleSelRect step[2];
    } SfTitleSelection;
    extern SfTitleSelection mTitleSelection;
    extern void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h);
    extern void iRunSelection(int32_t index);

    int32_t *xy = (int32_t *)&mTitleSelection;
    int32_t *b = &xy[index * 2];
    int32_t *wh = xy + 1;
    int32_t *a = &wh[index * 2];

    *a = 0;
    *b = 0;
    iSetSelection(index, 0, 0, 0, 0);
    iRunSelection(index);
}
