/* SF3 retail BIN/MENU.OVL +0x2964. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

void iChangeBriefing(int32_t item)
{
    extern int32_t *gBriefings;
    extern uint32_t mMenuChangeTime;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } mGenericMenuEntries[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[28];
    } mMenuModes[];
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void iMenuPopMenu(void);
    extern void TextRemoveString(SfAddress string);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t next = item + 1;
    if (next >= gBriefings[3]) {
        SysPlaySong(5, 0, 0, 0);
        return;
    }
    if (mMenuChangeTime < gSystemTick[0]) {
        struct SF2MenuMode32 *mode;
        if (next <= 0)
            iMenuPopMenu();
        else
            mCurItem = item;
        mode = &mMenuModes[10];
        TextRemoveString(mGenericMenuEntries[mode->count - 1].strings[0]);
        mode->count = 1;
        mGenericMenuEntries[0].text = (SfAddress)&gBriefings[next + 4];
        mMenuChangeTime = gSystemTick[0] + 10;
        SysPlaySong(5, 2, 0, 0);
    }
    if (next == gBriefings[3] - 1)
        iDrawInstructions(4, 10);
    else if (next <= 0)
        iDrawInstructions(1, 6);
    else
        iDrawInstructions(1, 4);
}
