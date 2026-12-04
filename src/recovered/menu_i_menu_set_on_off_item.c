/* SF3 retail BIN/MENU.OVL +0x18C0. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected)
{
    struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } *entry = item;
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    if (selected) {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 140, 240, 140);
            iSetStandardTargetRect(TextStringRect(entry->strings[2], 0));
        } else {
            TextSetStringIntensity(entry->strings[1], 240, 140, 140);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
            iSetStandardTargetRect(TextStringRect(entry->strings[1], 0));
        }
    } else {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 100, 60, 60);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
        } else {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 60, 100, 60);
        }
    }
}
