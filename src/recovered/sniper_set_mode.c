#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_sniper_set_mode.c, adapted to SF3 (player record +24, SF3 scope sound select; the two new globals have guessed names); names from the SF2 SYPHON.MAP. */

int SniperSetMode(uint8_t *player, unsigned char on)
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

    extern struct { char pad[29]; unsigned char mode; char pad2[6]; } gWeaponInfo[];
    extern void iSniperUpdateMode(uint8_t *, int);
    extern void iSniperClearMode(uint8_t *);
    /* SF3-only globals; names are guesses (no SF3 map). */
    extern short sf3SniperScopeSound;
    extern short sf3SniperScopeAltFlag[];

    if (on) {
        uint8_t *state = *(uint8_t **)(player + 16);
        int mode;
        if (state[12] == 8 && !BIT_ARRAY_TEST(state, 21)) {
            mode = 9;
        } else {
            mode = gWeaponInfo[*(int *)(*(uint8_t **)(player + 32) + 228)].mode;
        }
        if (mode)
            sf3SniperScopeSound = sf3SniperScopeAltFlag[0] == 0 ? 60 : 173;
        iSniperUpdateMode(player, mode);
    } else {
        iSniperClearMode(player);
    }
    return *(int *)(*(uint8_t **)(player + 32) + 540) == 0;
}
