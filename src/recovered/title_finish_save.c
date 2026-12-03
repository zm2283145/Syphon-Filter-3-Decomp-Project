#include "sf3/recovered.h"

// SYM titleByte_80122358=0x80122358
// SYM mContinueToNextLevel=0x80157418
// SYM mTitleMode=0x8015741C
// SYM TitleCallee_801520AC=0x801520AC
// SYM TitleCallee_80062D10=0x80062D10
// SYM TitleCallee_800A6C8C=0x800A6C8C
extern int8_t titleByte_80122358;
extern int32_t mContinueToNextLevel;
extern int32_t mTitleMode;
extern void TitleCallee_801520AC(void);
extern void TitleCallee_80062D10(int32_t a, int32_t b);
extern void TitleCallee_800A6C8C(void);

void iTitleFinishSave(void)
{
    if (titleByte_80122358 == 0) {
        TitleCallee_801520AC();
        if (mContinueToNextLevel)
            mTitleMode = 19;
        else
            mTitleMode = 17;
    } else {
        TitleCallee_80062D10(0, 10);
        TitleCallee_800A6C8C();
    }
}
