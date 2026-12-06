/* SF3 retail BIN/TITLE2.OVL +0x9358: Title2Function_09358 (320 bytes), the TITLE2 counterpart of TITLE iTitleLeave; its 320-byte .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* Title2Function_09358 (offset placeholder; TITLE2 counterpart of TITLE iTitleLeave): deletes the six row sprites, flushes the text camera list and leaves the current title mode (save/load or new-game setup). Renamed labels: titleLevel_80158DD0->titleLevel_8015E0B0. */
typedef struct TitleSprite44 { uint8_t unknown0[40]; uint8_t sprite[4]; } TitleSprite44;
extern uint8_t *mData;
extern void TitleCallee_8002C728(void);
extern int32_t mTitleMode;
extern int32_t titleLevel_8015E0B0;
extern uint8_t titleByte_80122374;
extern uint8_t titleFlagA_80121B78;
extern uint8_t titleFlagB_80121B79;
extern int32_t titleWord_80122020;
extern int32_t titleWord_8012236C;
extern int32_t titleTime_801223B8;
extern uint8_t titleHalf_80121B76;
extern uint8_t titleByte_80121B7B;
extern void EGSListFlush(SfAddress *list);
extern void TitleCallee_8002ACBC(int32_t level, int32_t a, int32_t b);
extern void TitleCallee_8002C888(int32_t a);

void Title2Function_09358(void)
{
    int32_t i;
    int32_t offset;

    for (i = 0, offset = 0x9BD8; i < 6; i++, offset += 44) {
        TitleSprite44 *row = (TitleSprite44 *)(mData + offset);
        if (row->sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)row);
    }
    EGSListFlush((SfAddress *)((uint8_t *)gTextCamera + 148));
    titleByte_80121B7B = 0;
    TitleCallee_8002C728();
    switch (mTitleMode) {
    case 17:
        titleWord_80122020 = 0;
        TitleCallee_8002ACBC(titleLevel_8015E0B0, 1, !titleByte_80122374);
        break;
    case 18:
        TitleCallee_8002ACBC(titleLevel_8015E0B0, !titleWord_8012236C, !titleWord_8012236C);
        break;
    case 19:
        TitleCallee_8002ACBC(titleLevel_8015E0B0, !titleWord_8012236C, !titleWord_8012236C);
        break;
    case 20:
        titleFlagA_80121B78 = 0;
        titleByte_80122374 = 0;
        titleHalf_80121B76 = 0;
        TitleCallee_8002C888(5);
        break;
    }
}
