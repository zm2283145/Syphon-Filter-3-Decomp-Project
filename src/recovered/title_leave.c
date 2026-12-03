#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM gTextCamera=0x80122720
// SYM EGSDisplayDeleteSprite=0x80012918
// SYM TitleCallee_8002C728=0x8002C728
// SYM mTitleMode=0x8015741C
// SYM titleLevel_80158DD0=0x80158DD0
// SYM titleByte_80122374=0x80122374
// SYM titleFlagA_80121B78=0x80121B78
// SYM titleFlagB_80121B79=0x80121B79
// SYM titleWord_80122020=0x80122020
// SYM titleWord_8012236C=0x8012236C
// SYM titleTime_801223B8=0x801223B8
// SYM titleHalf_80121B76=0x80121B76
// SYM TitleCallee_8002ACBC=0x8002ACBC
// SYM TitleCallee_8002C888=0x8002C888
typedef struct TitleSprite44 { uint8_t unknown0[40]; uint8_t sprite[4]; } TitleSprite44;
extern uint8_t *mData;
extern void TitleCallee_8002C728(void);
extern int32_t mTitleMode;
extern int32_t titleLevel_80158DD0;
extern uint8_t titleByte_80122374;
extern uint8_t titleFlagA_80121B78;
extern uint8_t titleFlagB_80121B79;
extern int32_t titleWord_80122020;
extern int32_t titleWord_8012236C;
extern int32_t titleTime_801223B8;
extern int16_t titleHalf_80121B76;
extern void TitleCallee_8002ACBC(int32_t level, int32_t a, int32_t b);
extern void TitleCallee_8002C888(int32_t a);

void iTitleLeave(void)
{
    int32_t i;
    int32_t offset;

    for (i = 0, offset = 0x9BD8; i < 6; i++, offset += 44) {
        TitleSprite44 *row = (TitleSprite44 *)(mData + offset);
        if (row->sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)row);
    }
    TitleCallee_8002C728();
    switch (mTitleMode) {
    case 17:
        titleFlagA_80121B78 = 0;
        titleFlagB_80121B79 = 0;
        titleWord_80122020 = 0;
        TitleCallee_8002ACBC(titleLevel_80158DD0, 1, !titleByte_80122374);
        break;
    case 19:
        TitleCallee_8002ACBC(titleLevel_80158DD0, !titleWord_8012236C, !titleWord_8012236C);
        break;
    case 20:
        titleFlagA_80121B78 = 1;
        titleFlagB_80121B79 = 0;
        titleTime_801223B8 = 0;
        titleByte_80122374 = 1;
        titleHalf_80121B76 = 0;
        TitleCallee_8002C888(5);
        break;
    case 21:
        titleFlagA_80121B78 = 1;
        titleFlagB_80121B79 = 0;
        titleTime_801223B8 = 0;
        titleByte_80122374 = 0;
        titleHalf_80121B76 = 1;
        TitleCallee_8002C888(5);
        break;
    }
}
