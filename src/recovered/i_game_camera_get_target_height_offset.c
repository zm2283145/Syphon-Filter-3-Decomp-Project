/* iGameCameraGetTargetHeightOffset - NAME IS A GUESS (no SF2 prototype counterpart: the SF2 map has only iGameCameraSetMode
 * between iGameCameraResetFrameInfo and iGameCameraSetModeParams). For a target object of type 8 (byte +12) returns -32
 * when its bit 21 is set and the camera mode is 8..10 (mask 0x700), else 64 if 'want' is non-zero; 0 for other types.
 * The meaning of the returned offsets is a guess. */
#include <stdint.h>

int iGameCameraGetTargetHeightOffset(uint8_t *camera, uint8_t want)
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

