#include "sf3/recovered.h"

/* iPlayerRequestAction90 (GUESS name - SF3-only helper, no SYPHON.MAP counterpart; called once from 0x8003B59C in the
 * player dispatch). Requests CAS action 90 for the player gobj when: in multiplayer the player's model record has flag
 * 0x1000 and is named "BAGLAD"; or the 0x80121B78 mode flag is set and player word 0x8012D6B4 has flag 0x1000; or, in
 * single player outside that mode, bit (level 0x8012E2C4) of bit array 0x801223FC is clear - in which case the request
 * goes to player 1's gobj. Global names are guesses. */
extern uint8_t sf_sys_alt_flag_80121B78;
extern uint32_t sf_player_flags_8012D6B4;
extern int16_t sf_level_index_8012E2C4;
extern uint32_t sf_level_bits_801223FC[];
extern char sf_str_BAGLAD_80121DDC[8];
extern int strcmp(const char *a, const char *b);
extern void CASRequestAction(int32_t id, int32_t action);
extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");

void iPlayerRequestAction90(uint8_t *gobj)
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
    if (gMultiPlayerFlag) {
        uint8_t *model = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 1380);
        if ((*(uint32_t *)(model + 8) & 0x1000) && strcmp((char *)model, sf_str_BAGLAD_80121DDC)) {
            CASRequestAction(*(int16_t *)(gobj + 2), 90);
            return;
        }
    }
    if (sf_sys_alt_flag_80121B78 && (sf_player_flags_8012D6B4 & 0x1000)) {
        CASRequestAction(*(int16_t *)(gobj + 2), 90);
        return;
    }
    if (!gMultiPlayerFlag && !BIT_ARRAY_TEST(sf_level_bits_801223FC, sf_level_index_8012E2C4) && !sf_sys_alt_flag_80121B78)
        CASRequestAction(*(int16_t *)(gPlayerInfo_gobj + 2), 90);
#undef BIT_ARRAY_TEST
}