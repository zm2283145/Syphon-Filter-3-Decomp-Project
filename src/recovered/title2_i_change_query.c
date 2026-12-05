/* SF3 TITLE2 +0x4DF0: ported from SF2 src/recovered/title_overlay_ovla_d.c (iChangeQuery) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

void iChangeQuery(int32_t item)
{
    typedef struct { uint8_t unknown0[20]; SfAddress *sprites; } SfTitleMenuView;
    typedef struct { int32_t count; SfTitleMenuView *menu; uint8_t unknown8[24]; } SfTitleModeEntry;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern SfTitleModeEntry mModes[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(SfAddress text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t which, SfAddress *texts, int32_t item);
    SfAddress *sprites;

    if (mTitleMode == 1 && mQueryType != 2)
        return;
    sprites = mModes[mTitleMode].menu->sprites;
    if (item < mModes[mTitleMode].count && item >= 0) {
        TextSetStringIntensity(sprites[mCurItem[0]], 110, 130, 200);
        {
            int32_t *current = mCurItem;
            *current = item;
            TextSetStringIntensity(sprites[mCurItem[0]], 180, 180, 240);
            iSetTextRect(0, sprites, *current);
        }
    }
}
