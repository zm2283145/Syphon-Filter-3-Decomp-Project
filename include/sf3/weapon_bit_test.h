#ifndef SF3_WEAPON_BIT_TEST_H
#define SF3_WEAPON_BIT_TEST_H

#include <stdint.h>

/* The two low address bits select the first byte within an aligned word. */
#define SF3_WEAPON_BIT_TEST(ptr, idx, aligned, unit) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uintptr_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uintptr_t)bits_ & (aligned)); \
        } \
        word_ = index_ >> 5; \
        mask_ = (unit) << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })

#endif
