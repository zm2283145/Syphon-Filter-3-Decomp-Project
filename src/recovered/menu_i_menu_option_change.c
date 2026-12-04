/* SF3 retail BIN/MENU.OVL +0x3F4C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

int32_t iMenuOptionChange(int32_t direction)
{
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mOptionMenuEntries[];
    extern void iMenuOptionVolumeChange(int32_t direction);
    extern void iMenuVolumeSfx(void);
    extern void iMenuVolumeMusic(void);
    extern void iMenuVolumeXA(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected);
    struct SF2MenuEntry12 *entry = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 4:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeSfx();
        return 1;
    case 5:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeMusic();
        return 1;
    case 6:
        iMenuOptionVolumeChange(direction);
        iMenuVolumeXA();
        return 1;
    case 7:
        SysPlaySong(5, 2, 0, 0);
        direction = direction > 0;
        SysSoundSetStereoFlag(direction);
        iMenuSetOnOffItem(entry, direction, 1);
        return 1;
    }
    return 0;
}
