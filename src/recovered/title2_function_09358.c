/* SF3 retail BIN/TITLE2.OVL +0x9358..+0x9818: iTitleLeave (320 bytes), Title2Function_09498 (488) and Title2Function_09680 (408), linked as one 1,216-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iTitleLeave (offset placeholder; TITLE2 counterpart of TITLE iTitleLeave): deletes the six row sprites, flushes the text camera list and leaves the current title mode (save/load or new-game setup). Renamed labels: titleLevel_80158DD0->titleLevel_8015E0B0. */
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

void iTitleLeave(void)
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

/* Title2Function_09498 (offset placeholder): TITLE2 per-frame title update (counterpart of TITLE TitleFunction_061D4). Renamed labels: D_80150B58->D_80150E40, D_8015744C->D_8015CCFC, iRunSelection->Title2Function_0195C, func_80153ABC->func_80154A74, func_80156328->func_80158DEC, func_80156548->func_80159768, iTitleLeave->iTitleLeave. */

void Title2Function_09498(void) {
    extern int32_t D_8015E5E0;
    extern int32_t D_8015E5E4;
    extern int32_t D_8015E5E8;
    extern int32_t D_8015E5EC;
    extern int32_t mDataWord __asm__("mData"); /* integer view; the file-scope declaration above is a byte pointer */
    extern int32_t mNewMenu;
    extern uint32_t mTitleModeU __asm__("mTitleMode"); /* unsigned view; the file-scope declaration above is signed */
    extern void (*D_8015CCFC[][8])(void);
    extern void InterfaceAnimate(int32_t);
    extern void TextUpdate(void);
    extern void Title2Function_0195C(int32_t);
    extern void iTitleLeave(void);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t);
    extern void func_80158DEC(int32_t);
    extern void func_80159768(uint32_t);
    extern void func_800C54EC(int32_t);
    extern void func_80154A74(void);
    extern uint32_t D_80150E40[];
#define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
    extern uint32_t sysTick __asm__("gSystemTick");
    extern uint8_t titleFlagB_80121B79;
    uint32_t mode;

    mode = mTitleModeU;
    InterfaceAnimate(0);
    TextUpdate();
    if (D_8015E5E0 != 0 || D_8015E5E4 != 0) {
        Title2Function_0195C(0);
    }
    if (D_8015E5E8 != 0 || D_8015E5EC != 0) {
        Title2Function_0195C(1);
    }
    if (mode >= 0x11) {
        iTitleLeave();
        return;
    }
    if (mode == 0x10) {
        if (sysTick < 0x28) {
            iTitleStart();
            iTitlePushMode(3);
            return;
        }
        iTitleStart();
        iTitlePushMode(0);
        return;
    }
    if (mNewMenu != 0) {
        func_80158DEC(mNewMenu);
    } else {
        if (D_8015CCFC[mode][0] != 0) {
            D_8015CCFC[mode][0]();
        }
        if (mode == mTitleModeU) {
            func_80159768(mode);
        }
        if (BFT(D_80150E40, mode)) {
            func_800C54EC(mDataWord + 0x17CE0);
        }
    }
    if (mTitleModeU != 3 && mTitleModeU < 0x10) {
        func_80154A74();
    }
}

/* Title2Function_09680 (offset placeholder): saves/restores the player selections and names and returns to the title interface. */
void Title2Function_09680(int32_t arg)
{
    /* Two native single-player names contain eight characters. Their NUL
     * occupies the selection byte at +8. Keep the full record accessible
     * to strcpy, including this overlap, as on the original hardware. */
    typedef uint8_t Title2PlayerRec[68];
    extern Title2PlayerRec D_8012D6AC[2];
    extern int16_t D_8015C7A4[4];
    extern int32_t D_8015CCC8;
    extern uint8_t D_8012D734;
    extern char *D_8015C728[];
    extern char *D_8015C6BC[];
    extern uint16_t D_80121B72;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t titleByte_80121B7B;
    extern int32_t mTitleMode;
    extern char *strcpy(char *dst, const char *src);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t mode);

    D_8015C7A4[0] = D_8012D6AC[0][8];
    D_8015C7A4[1] = D_8012D6AC[1][8];
    D_8015C7A4[2] = D_8012D734;
    D_8015C7A4[3] = D_80121B72;
    D_8015CCC8 = arg;
    if (mTitleMode == 16) {
        iTitleStart();
        iTitlePushMode(0);
        if (gMultiPlayerFlag) {
            iTitlePushMode(8);
            if (titleByte_80121B7B)
                iTitlePushMode(13);
        } else
            iTitlePushMode(15);
    }
    D_8012D6AC[1][8] = D_8015C7A4[1];
    D_8012D734 = D_8015C7A4[2];
    D_8012D6AC[0][8] = D_8015C7A4[0];
    if (!gMultiPlayerFlag)
        strcpy((char *)D_8012D6AC[0], D_8015C728[D_8015C7A4[0]]);
    else {
        strcpy((char *)D_8012D6AC[0], D_8015C6BC[D_8015C7A4[0]]);
        strcpy((char *)D_8012D6AC[1], D_8015C6BC[D_8015C7A4[1]]);
    }
    if (arg != -1)
        iTitlePushMode(2);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}
