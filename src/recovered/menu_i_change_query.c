/* SF3 retail BIN/MENU.OVL +0x2ACC. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

void iChangeQuery(int32_t item)
{
    extern int32_t mQueryType;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mQueryMenuEntries[];
    extern void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    SfAddress *strings;
    if ((uint32_t)mQueryType < 2) {
        iSetTargetRect(0, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 2, 0, 0);
    strings = (SfAddress *)mQueryMenuEntries[1].string;
    if (item >= 2)
        item = 0;
    else if (item < 0)
        item = 1;
    TextSetStringIntensity(strings[mCurItem], 110, 130, 200);
    mCurItem = item;
    TextSetStringIntensity(strings[item], 180, 180, 240);
    iSetStandardTargetRect(TextStringRect(strings[mCurItem], 0));
}
