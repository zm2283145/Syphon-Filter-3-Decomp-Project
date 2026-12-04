/* SF3 retail BIN/MENU.OVL +0x14D0. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb4.c (MIT). */
#include "sf2/recovered.h"

void iMenuPushMenu(int32_t mode)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern void iMenuSetMenu(int32_t mode);
    int32_t i;
    while (mPrevMenuDepth >= 10) {
        for (i = 0; i < 10; i++) {
            mPrevMenuModes[i].mode = mPrevMenuModes[i + 1].mode;
            mPrevMenuModes[i].item = mPrevMenuModes[i + 1].item;
        }
        mPrevMenuDepth--;
    }
    mPrevMenuModes[mPrevMenuDepth].mode = mMenuMode;
    mPrevMenuModes[mPrevMenuDepth].item = mCurItem;
    mPrevMenuDepth++;
    iMenuSetMenu(mode);
}
