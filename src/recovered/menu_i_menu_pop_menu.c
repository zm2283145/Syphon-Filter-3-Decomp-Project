/* SF3 retail BIN/MENU.OVL +0x15D4. Counterpart name from the SF2 SYPHON.MAP
 * (iMenuPopMenu follows iMenuPushMenu there with the same 160-byte extent).
 * Inverse of iMenuPushMenu: pops the saved mode/item pair. */
#include "sf2/recovered.h"

void iMenuPopMenu(void)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[20];
        void (*select)(int32_t item);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern void MenuResumeAudio_0478(void);
    extern void iMenuSetMenu(int32_t mode);
    MenuResumeAudio_0478();
    if (mPrevMenuDepth != 0) {
        mPrevMenuDepth--;
        iMenuSetMenu(mPrevMenuModes[mPrevMenuDepth].mode);
        mCurItem = mPrevMenuModes[mPrevMenuDepth].item;
        if (mMenuMode == 0) {
            mMenuModes[0].select(mCurItem);
        }
    }
}
