#include "sf3/recovered.h"

/* iPlayerOpenWeaponMenuCheck (GUESS name - SF3-only routine in the PlayerUseCAS area, no SYPHON.MAP counterpart and no
 * direct caller). Unless the player's held object is of kind 9 or 4, or has state bit 12 or 32 set, or has bit 35 set
 * without bit 1, calls InterfaceWeaponSelect (SYPHON.MAP name by position, 0x8005E8B8) on
 * the player's interface (+240 of the player info) with (1, 0). */
extern void InterfaceWeaponSelect(uint8_t *iface, int32_t on, int32_t mode);

void iPlayerOpenWeaponMenuCheck(uint8_t *gobj)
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
    uint8_t *obj = *(uint8_t **)(gobj + 16);

    if (obj[12] == 9 || obj[12] == 4)
        return;
    if (BIT_ARRAY_TEST(obj, 12))
        return;
    if (BIT_ARRAY_TEST(obj, 32))
        return;
    if (BIT_ARRAY_TEST(obj, 35) && !BIT_ARRAY_TEST(obj, 1))
        return;
    InterfaceWeaponSelect(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 240), 1, 0);
#undef BIT_ARRAY_TEST
}