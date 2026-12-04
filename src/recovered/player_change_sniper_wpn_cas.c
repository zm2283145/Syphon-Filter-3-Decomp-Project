#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern uint8_t **gGobjArray;
extern int SniperSetMode(uint8_t *player, unsigned char on);

void PlayerChangeSniperWpnCAS(short id)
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
    uint8_t *gobj = gGobjArray[id];
    if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 9))
        SniperSetMode(gobj, 1);
}