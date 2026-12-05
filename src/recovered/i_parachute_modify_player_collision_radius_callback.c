/* iParachuteModifyPlayerCollisionRadius_Callback: ported from SF2 src/recovered/sf2_sweep_round6.c (sf_func_80041920, SF2 0x80041920, 160 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from SF2 SYPHON.MAP by position and size (0xA0 bytes between iParachuteRevertPlayerCollisionRadiusAfterDetached and MultiPlayerLensFlare in both). */
#include "sf2/recovered.h"

void iParachuteModifyPlayerCollisionRadius_Callback(uint8_t *gobj) {
    extern void iParachuteIncreasePlayerCollisionRadiusWhileAttached(uint8_t *);
    extern void iParachuteRevertPlayerCollisionRadiusAfterDetached(uint8_t *);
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
    uint8_t *g = gobj;

    if (BFT(*(uint8_t **)(gobj + 0x10), 0x22)) {
        iParachuteIncreasePlayerCollisionRadiusWhileAttached(gobj);
        EGSDisplayQueueInterrupt((SfAddress)iParachuteModifyPlayerCollisionRadius_Callback, 1, (uint32_t)gobj);
    } else {
        iParachuteRevertPlayerCollisionRadiusAfterDetached(g);
    }
}
