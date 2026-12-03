#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM TitleCallee_800B0B88=0x800B0B88
// SYM TitleCallee_800B0BE0=0x800B0BE0
// SYM titleLevel_80158DD0=0x80158DD0
// SYM mContinueToNextLevel=0x80157418
// SYM titleFlagA_80121B78=0x80121B78
// SYM titleFlagC_80121B7A=0x80121B7A
// SYM titleFlagB_80121B79=0x80121B79
// SYM iTitlePushMode=0x80151AF4
// SYM TitleCallee_80058EE4=0x80058EE4
// SYM iTitlePopMode=0x80151B64
// SYM iQuery=0x80152408
// SYM titleQueryWindow_8015E91C=0x8015E91C
// SYM titleQueryCallback_8015236C=0x8015236C
extern uint8_t *mData;
extern uint8_t TitleCallee_800B0B88(uint8_t *data);
extern int32_t TitleCallee_800B0BE0(uint8_t *data);
extern int32_t titleLevel_80158DD0;
extern int32_t mContinueToNextLevel;
extern uint8_t titleFlagA_80121B78;
extern uint8_t titleFlagC_80121B7A;
extern uint8_t titleFlagB_80121B79;
extern void iTitlePushMode(int32_t mode);
extern void TitleCallee_80058EE4(int32_t a, int32_t b);
extern void iTitlePopMode(void);
extern void iQuery(SfAddress window, int32_t a, int32_t b, void (*callback)(int32_t));
extern SfAddress titleQueryWindow_8015E91C;
extern void titleQueryCallback_8015236C(int32_t choice);

void iTitleLoadComplete(void)
{
    if (TitleCallee_800B0B88(mData + 4)) {
        int32_t level = TitleCallee_800B0BE0(mData + 4);
        titleLevel_80158DD0 = level;
        mContinueToNextLevel = 1;
        titleFlagA_80121B78 = 0;
        titleFlagC_80121B7A = 0;
        titleFlagB_80121B79 = 0;
        if (level < 19) {
            iTitlePushMode(11);
        } else {
            TitleCallee_80058EE4(0, 0);
            iTitlePopMode();
            iTitlePushMode(9);
        }
    } else {
        iQuery(titleQueryWindow_8015E91C, 1, 0, titleQueryCallback_8015236C);
    }
}
