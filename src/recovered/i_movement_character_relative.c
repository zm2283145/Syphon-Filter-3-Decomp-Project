#include "sf3/recovered.h"

/* iMovementCharacterRelative: SYPHON.MAP name (SF2 claude/sf2-match-main d406acf twin, opcode shape identical; ported
 * unchanged, claude match-main round 9). for a player gobj (gPlayerInfo / player 2) with a control record (+0x0C) and
 * stick record (+0x158): copies the stick vector (+0x08); a zero vector requests action 32 (stop) when the movement
 * type byte is 8. In move modes 6/9/10, forward input (z > 0) requests 27 (plus 123 when type bit 37 is set) unless
 * type bit 21 is set or the forward edge test (FriendlyGobjEdgeProcess 21) fails without bit 37; backward input
 * requests 69 unless bit 22 is set. Otherwise, with movement type 8, sideways input requests 30 / 31 after the edge
 * tests 14 / 13, or 32 when they fail. Fresh C; tagged bit-array tests as a statement-expression macro; the stick
 * record pointer is re-read after its null test */
void iMovementCharacterRelative(int16_t id)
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
    typedef struct { int32_t x, y, z, pad; } SfRelVec;
    extern uint8_t **sfRelGobjs __asm__("gGobjArray");
    extern uint8_t *sfRelPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfRelPlayer2 __asm__("sf_gPlayer2Info");
    extern uint8_t sfEdge(uint8_t *gobj, int32_t dir, int32_t flag) __asm__("FriendlyGobjEdgeProcess");
    extern void sfAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    uint8_t *gobj = sfRelGobjs[id];
    uint8_t *ctl;
    uint8_t *m;
    SfRelVec v;
    int32_t t;

    if ((gobj == sfRelPlayer1 || gobj == sfRelPlayer2) && gobj != 0
        && (ctl = *(uint8_t **)(gobj + 12)) != 0 && *(uint8_t **)(ctl + 344) != 0) {
        m = *(uint8_t **)(ctl + 344);
        v = *(SfRelVec *)(m + 8);
        if (v.x == 0 && v.y == 0 && v.z == 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8)
                goto stop;
            return;
        }
        t = *(int32_t *)(m + 56);
        if (t == 6 || t == 9 || t == 10) {
            if (v.z > 0) {
                if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 21))
                    return;
                if (!sfEdge(gobj, 21, 0) && !BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 37))
                    return;
                if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 37))
                    sfAction(*(int16_t *)(gobj + 2), 123);
                sfAction(*(int16_t *)(gobj + 2), 27);
            } else if (v.z < 0) {
                if (!BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 22))
                    sfAction(*(int16_t *)(gobj + 2), 69);
            }
        } else if (v.x < 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
                if (sfEdge(gobj, 14, 1))
                    sfAction(*(int16_t *)(gobj + 2), 30);
                else
                    goto stop;
            }
        } else if (v.x > 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
                if (sfEdge(gobj, 13, 1))
                    sfAction(*(int16_t *)(gobj + 2), 31);
                else
                    goto stop;
            }
        }
    }
    return;
stop:
    sfAction(*(int16_t *)(gobj + 2), 32);
#undef BIT_ARRAY_TEST
}
