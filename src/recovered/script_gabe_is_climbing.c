#include "sf3/script.h"

/* SF2 prototype SYPHON.MAP ssGabeIsClimbing (masked-relocation match). The tagged bit-array test is written as the
 * statement-expression macro (README technique 1) so the bits pointer is copied before the index is formed. */

uint32_t ssGabeIsClimbing(void)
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
    uint8_t *state = *(uint8_t **)(uintptr_t)(gPlayerInfo + 0x10u);

    return state[0xc] == 8 || BIT_ARRAY_TEST(state, 13);
}