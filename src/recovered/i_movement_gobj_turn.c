#include "sf3/recovered.h"

/* SF3 MAIN 0x8006DB90 (804 bytes). iMovementGobjTurn: twin of SF2 iMovementGobjTurn (SF2 0x8006B720, prototype
 * SYPHON.MAP name; opcode shape identical, 804 bytes), ported unchanged from SF2 claude/sf2-match-main 93716d3
 * (src/recovered/sf2_claude_main_r21.c); SF3 symbol addresses only. turns a non-player character toward its
 * controller's desired direction: skips type 6, hands players to JoystickGobjTurn, otherwise takes ratan2 of the
 * wanted x/z, wraps the delta to +-0x800, scales it by the turn speed chosen from the controller modes (0 when frozen,
 * mode pair 6/9/10 or type 9) and adds it to the gobj angular velocity y. Fresh C; the ratan2 result is stored through
 * a scalar int32 pointer into the 8-byte stack pair and the type pointer is read through a struct type, so the
 * scheduler may move that load above the store (gcc 2.7 alias rule: struct-varying vs scalar-fixed) */
void iMovementGobjTurn(uint8_t *gobj)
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
#define SF_TURN_MODE(m) ((m) == 6 || (m) == 9 || (m) == 10)
    typedef struct SfTurnVec { int32_t x, y, z, pad; } SfTurnVec;
    typedef struct SfTurnGobj { uint8_t pad[16]; uint8_t *type; } SfTurnGobj;
    extern uint8_t *sfTurnPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfTurnPlayer2 __asm__("sf_gPlayer2Info");
    extern void sfJoystickTurn(uint8_t *gobj, SfTurnVec *dir) __asm__("JoystickGobjTurn");
    uint8_t *ctl;
    SfTurnVec dir;
    SfTurnVec rot;
    struct { int32_t ang, delta; } r;
    SfTurnVec d;
    SfTurnVec t;
    int32_t speed;
    int32_t cur;

    ctl = *(uint8_t **)(*(uint8_t **)(gobj + 0xc) + 0x158);
    if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xc) + 0x154) & 0x82) == 2 || BIT_ARRAY_TEST(*(uint8_t **)(gobj + 0x10), 0x20)) {
        if ((*(uint8_t **)(gobj + 0x10))[0xc] == 6)
            return;
        if (gobj == sfTurnPlayer1 || gobj == sfTurnPlayer2) {
            sfJoystickTurn(gobj, &dir);
            return;
        }
        dir = *(SfTurnVec *)(ctl + 8);
        if (dir.x != 0 || dir.y != 0 || dir.z != 0) {
            rot = *(SfTurnVec *)(*(uint8_t **)(gobj + 0xc) + 0x80);
            cur = rot.y;
            *(int32_t *)&r = ratan2(dir.x, dir.z); /* scalar store: lets the gobj->type load move above it (sched alias rule) */
            if (BIT_ARRAY_TEST(((SfTurnGobj *)gobj)->type, 0x1a))
                speed = 0;
            else if (SF_TURN_MODE(*(int32_t *)(ctl + 0x38)) && !SF_TURN_MODE(*(int32_t *)(ctl + 0x3c)))
                speed = 0;
            else if ((*(uint8_t **)(gobj + 0x10))[0xc] == 9)
                speed = 0;
            else if (SF_TURN_MODE(*(int32_t *)(ctl + 0x38)) && SF_TURN_MODE(*(int32_t *)(ctl + 0x3c)))
                speed = *(int32_t *)ctl;
            else
                speed = *(int32_t *)(ctl + 4);
            r.delta = (r.ang - cur) & 0xfff;
            if (r.delta > 0x800)
                r.delta -= 0x1000;
            r.delta = speed * r.delta;
            memset(&t, 0, sizeof(t));
            t.x = 0;
            t.y = r.delta;
            t.z = 0;
            d = t;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf0) += d.x;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf4) += d.y;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf8) += d.z;
        }
    }
#undef BIT_ARRAY_TEST
#undef SF_TURN_MODE
}
