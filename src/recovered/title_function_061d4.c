/* SF3 retail BIN/TITLE.OVL +0x61D4: TitleFunction_061D4 (596 bytes), the per-frame title update. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round6.c (sf_func_80153E24). TitleFunction_061D4 (offset placeholder): per-frame title update - interface/text update, query windows, mode dispatch and plasma. Renamed labels: D_8014BD18->D_80150B58, D_80156C0C->D_8015744C, D_80158558->D_8015E5E0, D_8015855C->D_8015E5E4, D_80158560->D_8015E5E8, D_80158564->D_8015E5EC, func_800C26D4->func_800C54EC, func_8014CDB8->iRunSelection, func_8014F7D4->func_80153ABC, func_80152EC0->func_80156328, func_801538C4->func_80156548, func_80153D30->iTitleLeave. */
void TitleFunction_061D4(void) {
    extern int32_t D_8015E5E0;
    extern int32_t D_8015E5E4;
    extern int32_t D_8015E5E8;
    extern int32_t D_8015E5EC;
    extern int32_t mData;
    extern int32_t mNewMenu;
    extern uint32_t mTitleMode;
    extern void (*D_8015744C[][8])(void);
    extern void InterfaceAnimate(int32_t);
    extern void TextUpdate(void);
    extern void iRunSelection(int32_t);
    extern void iTitleLeave(void);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t);
    extern void func_80156328(int32_t);
    extern void func_80156548(uint32_t);
    extern void func_800C54EC(int32_t);
    extern void func_80153ABC(void);
    extern uint32_t D_80150B58[];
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

    mode = mTitleMode;
    InterfaceAnimate(0);
    TextUpdate();
    if (D_8015E5E0 != 0 || D_8015E5E4 != 0) {
        iRunSelection(0);
    }
    if (D_8015E5E8 != 0 || D_8015E5EC != 0) {
        iRunSelection(1);
    }
    if (mode >= 0x11) {
        iTitleLeave();
        return;
    }
    if (mode == 0x10) {
        if (sysTick < 0x28) {
            iTitleStart();
            if (titleFlagB_80121B79 == 0)
                iTitlePushMode(3);
            else
                iTitlePushMode(0);
            return;
        }
        if (gMultiPlayerFlag == 0) {
            TitleSaveScreen(0);
            return;
        }
        iTitleStart();
        iTitlePushMode(0);
        if (gMultiPlayerFlag != 0) {
            iTitlePushMode(8);
            iTitlePushMode(0xD);
        }
        return;
    }
    if (mNewMenu != 0) {
        func_80156328(mNewMenu);
    } else {
        if (D_8015744C[mode][0] != 0) {
            D_8015744C[mode][0]();
        }
        if (mode == mTitleMode) {
            func_80156548(mode);
        }
        if (BFT(D_80150B58, mode)) {
            func_800C54EC(mData + 0x17CE0);
        }
    }
    if (mTitleMode != 3 && mTitleMode < 0x10) {
        func_80153ABC();
    }
}
