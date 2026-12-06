/* SF3 retail BIN/TITLE.OVL +0x4408..+0x4508: iChangeChooser (256 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iChangeChooser: chooser item change (TITLE). */
/* iChangeChooser: Chooser item change: wraps the requested item (0 or below -> last, past the end -> 1), resets the header item to full intensity, dims the old current item, makes the requested item current and highlights it, then places the text rectangle on it. */
void iChangeChooser(int32_t item)
{
    struct TitleItem { int32_t f0; int32_t f4; int32_t *text; };
    extern int32_t D_801574B4;
    extern struct TitleItem titleSaveEntries_801573AC[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(int32_t text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct TitleItem *p;

    if (D_801574B4 > 0) {
        if (item <= 0)
            item = D_801574B4 - 1;
        else if (item >= D_801574B4)
            item = 1;
        p = titleSaveEntries_801573AC;
        TextSetStringIntensity(*p->text, 180, 180, 240);
        p = &titleSaveEntries_801573AC[mCurItem[0]];
        TextSetStringIntensity(*p->text, 110, 130, 200);
        mCurItem[0] = item;
        p = &titleSaveEntries_801573AC[item];
        TextSetStringIntensity(*p->text, 180, 180, 240);
        iSetTextRect(0, p->text, 0);
    }
}
