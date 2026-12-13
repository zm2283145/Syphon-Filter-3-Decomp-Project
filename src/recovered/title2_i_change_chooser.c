/* SF3 retail BIN/TITLE2.OVL +0x4EDC..+0x4FDC: iChangeChooser (256 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iChangeChooser: chooser item change (TITLE2 copy). Renamed labels: Title2SetTextRect_4E20->iSetTextRect. */
/* iChangeChooser: Chooser item change: wraps the requested item (0 or below -> last, past the end -> 1), resets the header item to full intensity, dims the old current item, makes the requested item current and highlights it, then places the text rectangle on it. */
void iChangeChooser(int32_t item)
{
    struct TitleItem { int32_t f0; int32_t f4; int32_t *text; };
    extern int32_t D_8015CD64;
    extern struct TitleItem title2SaveEntries_8015CC5C[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(int32_t text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct TitleItem *p;

    if (D_8015CD64 > 0) {
        if (item <= 0)
            item = D_8015CD64 - 1;
        else if (item >= D_8015CD64)
            item = 1;
        p = title2SaveEntries_8015CC5C;
        TextSetStringIntensity(*p->text, 180, 180, 240);
        p = &title2SaveEntries_8015CC5C[mCurItem[0]];
        TextSetStringIntensity(*p->text, 110, 130, 200);
        mCurItem[0] = item;
        p = &title2SaveEntries_8015CC5C[item];
        TextSetStringIntensity(*p->text, 180, 180, 240);
        iSetTextRect(0, p->text, 0);
    }
}
