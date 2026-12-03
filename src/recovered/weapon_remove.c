#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_remove.c with SF3 field offsets/constants (204->228); names from the SF2 SYPHON.MAP. */

void WeaponRemove(uint8_t *player, int weapon)
{
#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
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
        bits_[word_] &= ~mask_; \
    })

    extern int WeaponGetNextID(uint8_t *);
    extern void WeaponSelect(uint8_t *, int, int);
    struct inv { uint32_t bits[2]; uint16_t ammo[32][2]; };
    struct inv *inv = (struct inv *)(*(uint8_t **)(player + 32) + 60);
    uint16_t *ammo = inv->ammo[weapon];

    if (*(int *)(*(uint8_t **)(player + 32) + 228) == weapon)
        WeaponSelect(player, WeaponGetNextID(player), 0);
    ammo[0] = 0;
    ammo[1] = 0;
    BIT_ARRAY_CLEAR(inv, weapon);
}
