#include "sf3/recovered.h"

/* iJoystickUpdateRetreatState: SYPHON.MAP name by position (SF2: iJoystickGobjPrepareGetBehind ->
 * iJoystickUpdateRetreatState, same 448-byte size). Retreat state machine for the joystick block (+492 state,
 * previous state written to +488): a locked target kind 3 at +504 keeps the retreat (4, or 5 when it was 5);
 * otherwise, for an object kind 1..2 with no camera override (+308) and no joystick lock (+26), a moving stick
 * (vector copied from +296) whose third component crosses -2633 (from idle/arm) or stays at or below 2633 (from
 * retreat) steps idle -> arm (counter +332 = -1) -> retreat (counter decremented until below -2) and settles in 4/5;
 * a centred stick arms (1), or ends a retreat (3). Fresh C from the disassembly and the main-a r11 draft. Keys:
 * the body is a do { } while (0) block whose exits are breaks, so loop.c hoists the two thresholds into
 * registers ahead of it (retail li before the state test and in its delay slot, compared with slt); every exit
 * through a break re-sets state 0; the bit test of the object's flag word (+16, bit 1) assigns a state that every
 * path overwrites, so only its condition survives. Two documented local register hints (no instructions): the
 * joystick block in $6 and the low threshold in $4 fix the leftover allocation order. */
void iJoystickUpdateRetreatState(uint8_t *gobj)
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
    struct v4 { int32_t a, b, c, d; };
    uint8_t *info = *(uint8_t **)(gobj + 32);
    register uint8_t *joy asm("$6") = *(uint8_t **)(info + 244);
    uint8_t *cam = *(uint8_t **)(info + 248);
    uint32_t old = *(uint32_t *)(joy + 492);
    struct v4 s = *(struct v4 *)(joy + 296);
    uint8_t *sub = joy + 280;
    uint32_t state;
    register int32_t lo asm("$4");
    int32_t hi;

    if (joy[529] != 1 && BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 1))
        state = 0;
    lo = -2633;
    hi = 2633;
    do {
        if (*(uint32_t *)(joy + 492) >= 2 && *(int32_t *)(joy + 504) == 3) {
            state = 4;
            if (old == 5)
                state = 5;
        } else {
            state = 0;
            if ((uint32_t)((*(uint8_t **)(gobj + 16))[12] - 1) < 2 && *(int32_t *)(cam + 308) == 0 && joy[26] == 0) {
                if (s.a || s.b || s.c) {
                    if (old < 2) {
                        if (s.c >= lo) {
                            state = 0;
                            break;
                        }
                    } else {
                        if (s.c > hi) {
                            state = 0;
                            break;
                        }
                    }
                    if (old == 1) {
                        *(int32_t *)(sub + 52) = -1;
                        state = 2;
                    } else if (old == 2) {
                        if (*(int32_t *)(sub + 52) < -2) {
                            state = 4;
                        } else {
                            *(int32_t *)(sub + 52) = *(int32_t *)(sub + 52) - 1;
                            state = 2;
                        }
                    } else {
                        state = 5;
                        if (old == 4)
                            state = 4;
                    }
                } else {
                    state = 1;
                    if (old == 2)
                        state = 3;
                }
            }
        }
    } while (0);
    *(uint32_t *)(joy + 488) = old;
    *(uint32_t *)(joy + 492) = state;
#undef BIT_ARRAY_TEST
}
