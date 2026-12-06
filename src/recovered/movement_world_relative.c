/* SF3 MAIN 0x8006DEB4: ported from SF2 src/recovered/sf2_sweep_round6.c (sf_func_8006BA44) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

void iMovementWorldRelative(int16_t idx) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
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
    uint8_t *g;
    uint8_t *p;
    uint8_t *q;
    int32_t a;
    int32_t b;

    g = (uint8_t *)gGobjArray[idx];
    if (g == 0) {
        return;
    }
    p = *(uint8_t **)(g + 0xC);
    if (p == 0) {
        return;
    }
    q = *(uint8_t **)(p + 0x158);
    if (q == 0) {
        return;
    }
    a = *(int32_t *)(q + 0x3C);
    b = *(int32_t *)(q + 0x38);
    if ((a == 7 || a == 8) && (b == 6 || b == 9 || b == 10)) {
        if (BFT(*(uint8_t **)(g + 0x10), 0x14)) {
            CASRequestAction(*(int16_t *)(g + 2), 0x39);
        } else if (g != gPlayerInfo[0] && g != sf_gPlayer2Info[0]) {
            CASRequestAction(*(int16_t *)(g + 2), 6);
        } else {
            CASRequestAction(*(int16_t *)(g + 2), b);
        }
        if (*(int32_t *)(*(uint8_t **)(g + 0x10) + 8) & 0x30) {
            CASRequestAction(*(int16_t *)(g + 2), b);
            CASRequestAction(*(int16_t *)(g + 2), 6);
            CASRequestAction(*(int16_t *)(g + 2), 0x64);
        }
    } else if ((a == 6 || a == 9 || a == 10) && (b == 7 || b == 8)) {
        if (BFT(*(uint8_t **)(g + 0x10), 0x14)) {
            if (((g == gPlayerInfo[0] || g == sf_gPlayer2Info[0]) && !(uint8_t)JoystickGobjIsInRetreat(g)) ||
                (g != gPlayerInfo[0] && g != sf_gPlayer2Info[0])) {
                CASRequestAction(*(int16_t *)(g + 2), 0x3A);
            }
        } else {
            CASRequestAction(*(int16_t *)(g + 2), b);
        }
        if (*(int32_t *)(*(uint8_t **)(g + 0x10) + 8) & 0x30) {
            CASRequestAction(*(int16_t *)(g + 2), b);
            CASRequestAction(*(int16_t *)(g + 2), 8);
            CASRequestAction(*(int16_t *)(g + 2), 0x64);
        }
    } else if ((b == 6 || b == 9 || b == 10) && g != gPlayerInfo[0] && g != sf_gPlayer2Info[0]) {
        CASRequestAction(*(int16_t *)(g + 2), 6);
    } else {
        CASRequestAction(*(int16_t *)(g + 2), b);
    }
}
