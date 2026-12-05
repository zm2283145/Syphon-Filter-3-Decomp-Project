/* SF3 retail BIN/MENU2.OVL +0x15B4. Counterpart name from the SF2 SYPHON.MAP
 * (iMenuPopMenu follows iMenuPushMenu there with the same 160-byte extent);
 * same body as MENU +0x15D4. Inverse of the MENU2 push at +0x14B0. */
#include "sf3/recovered.h"

void iMenuPopMenu(void)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SfMenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern struct SfMenuMode32 {
        int32_t count;
        uint8_t unknown_04[20];
        void (*select)(int32_t item);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern void MenuCallee_80146D80(void);
    extern void iMenuSetMenu(int32_t mode);
    MenuCallee_80146D80();
    if (mPrevMenuDepth != 0) {
        mPrevMenuDepth--;
        iMenuSetMenu(mPrevMenuModes[mPrevMenuDepth].mode);
        mCurItem = mPrevMenuModes[mPrevMenuDepth].item;
        if (mMenuMode == 0) {
            mMenuModes[0].select(mCurItem);
        }
    }
}
