#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: returns 5 when bit 30 of the gobj's tagged state bit array (+0x10) is set, else 4. Bit test written as the BIT_ARRAY_TEST statement-expression macro. Compiled with gcc-2.7.2-psx. */

int32_t GobjGetBit30State(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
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
        (bits_[word_] & mask_) != 0; \
    })
    int32_t state;
    state = 4;
    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 0x10), 30))
        state = 5;
    return state;
}
