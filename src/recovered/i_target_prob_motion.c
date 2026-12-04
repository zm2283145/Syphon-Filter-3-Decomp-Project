#include "sf3/recovered.h"

/* iTargetProbMotion: SF2 SYPHON.MAP name (iTargetProbCrouch, iTargetProbLos, iTargetProbMotion, iTargetProbAiming in both
 * games; SF3 976 bytes, SF2 852). Motion term of the NPC targeting probability. When the gobj is a player: in multiplayer a
 * target gobj with flag bit 10 gets -3000 at +48; the time since the player last changed movement (flag bit 20 vs
 * mTargetLastMoving, reset also when bit 1 is clear or bits 10/12/24 are set) gives +44 = ticks * motion rate (+28 -> +20,
 * capped by +22, single player only). When the target is a player: flag bit 10 (crouch-like) or bit 3 stamps the time and
 * loads +34/+32, otherwise the penalty grows with the level factor (gLevData +76) per tick until it reaches the base.
 * mTargetLastMoving (0x80122468, gp-relative file static) is a GUESSED name. */void iTargetProbMotion(uint8_t *gobj)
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
    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_gobj __asm__("gPlayer2Info");
    extern int32_t gExeTick;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gLevData;
    extern int32_t mTargetLastMoving;
    uint8_t *t = *(uint8_t **)(gobj + 20);
    uint8_t *o = (uint8_t *)gGobjArray[*(int16_t *)t];
    uint32_t ticks;

    if (gobj == gPlayerInfo_gobj || gobj == gPlayer2Info_gobj) {
        int32_t moving;
        uint32_t *flags;
        if (gMultiPlayerFlag && BIT_ARRAY_TEST(*(uint32_t **)(o + 16), 10))
            *(int16_t *)(t + 48) = -3000;
        flags = *(uint32_t **)(gobj + 16);
        moving = BIT_ARRAY_TEST(flags, 20);
        if (!BIT_ARRAY_TEST(flags, 1) || moving != mTargetLastMoving
            || BIT_ARRAY_TEST(flags, 10) || BIT_ARRAY_TEST(flags, 12)
            || BIT_ARRAY_TEST(flags, 24)) {
            mTargetLastMoving = moving;
            *(int32_t *)(t + 228) = gExeTick;
        }
        ticks = (uint32_t)(gExeTick - *(int32_t *)(t + 228)) >> 2;
        if (ticks > 100)
            ticks = 100;
        if (!gMultiPlayerFlag) {
            *(int16_t *)(t + 44) = *(int16_t *)(*(uint8_t **)(t + 28) + 20) * ticks;
            if (*(int16_t *)(*(uint8_t **)(t + 28) + 22) < *(int16_t *)(t + 44))
                *(int16_t *)(t + 44) = *(int16_t *)(*(uint8_t **)(t + 28) + 22);
        }
    } else if (o == gPlayerInfo_gobj || o == gPlayer2Info_gobj) {
        int32_t since;
        int32_t base;
        int32_t n;
        uint32_t *flags = *(uint32_t **)(o + 16);
        if (BIT_ARRAY_TEST(flags, 10)) {
            *(int32_t *)(t + 228) = -gExeTick;
            *(int16_t *)(t + 48) = *(uint16_t *)(*(uint8_t **)(t + 28) + 34);
            return;
        }
        if (BIT_ARRAY_TEST(flags, 3)) {
            *(int32_t *)(t + 228) = gExeTick;
            *(int16_t *)(t + 48) = *(uint16_t *)(*(uint8_t **)(t + 28) + 32);
            return;
        }
        since = *(int32_t *)(t + 228);
        base = *(int16_t *)(*(uint8_t **)(t + 28) + 32);
        if (since < 0) {
            since = -since;
            base = *(int16_t *)(*(uint8_t **)(t + 28) + 34);
        }
        n = (uint32_t)(gExeTick - since) >> 2;
        if (n > 100)
            n = 100;
        n = -n * *(int16_t *)(gLevData + 76);
        if (base < n)
            *(int16_t *)(t + 48) = base - n;
    }
}
