#include <stddef.h>
#include <stdint.h>

extern uint8_t mWeaponPrev[];

/* SF2 SYPHON.MAP names WeaponGetPreviousID. Walk the predecessor table
 * until a weapon is available, the search wraps, or the current weapon is reached. */
int WeaponGetPreviousID(uint8_t *gobj, int id)
{
#define BIT_ARRAY_TEST(ptr, idx, aligned, unit) ({ \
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
    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint32_t *available = (uint32_t *)(info + 60);
    int start = id;

    if (available != NULL) {
        int current;
        id = mWeaponPrev[id];
        current = *(int32_t *)(info + 228);
        if (id != current) {
            uint32_t *bits = available;
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                if (BIT_ARRAY_TEST(bits, id, alignMask, lowBit))
                    break;
                if (id == start)
                    break;
                id = mWeaponPrev[id];
            } while (id != stop);
        }
    }
    return id;
#undef BIT_ARRAY_TEST
}
