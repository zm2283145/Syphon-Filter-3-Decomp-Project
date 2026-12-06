#include "sf3/recovered.h"

/* SF3 MAIN 0x80052ABC (476 bytes). iJoystickUpdateStrafeState: SF2 prototype SYPHON.MAP name (0x8004F248, unique best
 * opcode-shape twin, ratio 1.000). Port of SF2 iJoystickUpdateStrafeState (zm2283145/Syphon-Filter-2-Decomp-Project
 * branch claude/sf2-match-main cced30b, src/recovered/sf2_claude_main_r10.c, SF2 0x8005155C, 476 bytes, all opcodes
 * equal) with the SF3 layout shift only: the strafe state block is player-info +0xF4 (SF2 +0xDC). One documented
 * register hint (st in $9), as in SF2. records the previous strafe state (+0x1F0) and picks the new one (+0x1F4):
 * unless the controller type (+12 of the pad block) is 8, scans the first three of four 28-byte stick records for a
 * non-zero direction (bit 7 of each word cleared on a stack copy through the tagged bit-array macro) with a non-zero
 * vector, then sets 1 (found, or mode 3/4), the mode itself (2) or 3 when the strafe mode byte (+0x1A) is set;
 * otherwise keeps a 2/3 state for pad types 1/2 when nothing was found, else clears it. The register-asm hint on st
 * ($9) emits no instruction; it keeps the state block in t1 as retail does */
void iJoystickUpdateStrafeState(uint8_t *joy)
{
    #define BIT_CLEAR(ptr, idx) { \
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
        }
    /* Register hint: retail keeps the strafe state block in t1. */
    register uint8_t *st __asm__("$9") = *(uint8_t **)(*(uint8_t **)(joy + 0x20) + 0xF4);
    uint8_t found;
    int32_t i;
    int32_t *base;
    uint8_t mode;

    *(int32_t *)(st + 0x1F0) = *(int32_t *)(st + 0x1F4);
    found = 0;
    base = *(int32_t **)(st + 0x60);
    if ((*(uint8_t **)(joy + 0x10))[0xC] != 8) {
        for (i = 0; i < 4; i++) {
            int32_t *e = &base[i * 7];
            int32_t a = e[0], b = e[1];
            BIT_CLEAR(&a, 7);
            BIT_CLEAR(&b, 7);
            if (i != 3 && (a != 0 || b != 0) && (e[2] != 0 || e[3] != 0 || e[4] != 0)) {
                found = 1;
                break;
            }
        }
        mode = st[0x1A];
        if (mode != 0) {
            if (found || mode == 3 || mode == 4)
                *(int32_t *)(st + 0x1F4) = 1;
            else if (mode == 2)
                *(int32_t *)(st + 0x1F4) = mode;
            else
                *(int32_t *)(st + 0x1F4) = 3;
            return;
        }
        if (!found) {
            uint8_t c = (*(uint8_t **)(joy + 0x10))[0xC];
            if ((c == 1 || c == 2) && (*(int32_t *)(st + 0x1F4) == 2 || *(int32_t *)(st + 0x1F4) == 3))
                return;
        }
    }
    *(int32_t *)(st + 0x1F4) = 0;
}
