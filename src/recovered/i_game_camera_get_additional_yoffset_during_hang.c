/* SF2 January SYPHON.MAP names this routine at 0x80031CE8. While the
 * followed object is hanging, its bit 21 and the camera mode select a
 * -32 offset. Otherwise the caller can request a +64 offset. */
#include <stdint.h>

int iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *camera, uint8_t want)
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
    uint8_t *obj = *(uint8_t **)(*(uint8_t **)(camera + 220) + 16);
    int mode = *(int32_t *)(camera + 308);

    if (obj[12] == 8) {
        if (BIT_ARRAY_TEST(obj, 21) && ((1792 >> mode) & 1))
            return -32;
        return (want != 0) << 6;
    }
    return 0;
}

