/* SF3 MAIN 0x8001AC10: ported from SF2 src/recovered/sf2_sweep_round13.c (EGSDisplayHAnimate) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* EGSDisplayHAnimate: Advances a hierarchical animation stream: handles loop and end markers, fires the sequence callback, decodes the next frame and stops the animation when it ends. */
void EGSDisplayHAnimate(uint8_t *display, uint8_t *sq) {
    uint8_t *cur;
    uint8_t *def;
    uint8_t *base;
    int32_t tag;
    int32_t flags;
    int32_t (*cb)(uint8_t *, int32_t, int32_t);
    uint8_t *owner;
    /* Register hint: retail keeps the sequence pointer in s2 and the cursor in s1. */
    register uint8_t *seq __asm__("$18") = sq;

    owner = display;
    cur = *(uint8_t **)(seq + 0x10);
    def = *(uint8_t **)(*(uint8_t **)(display + 0x10) + 0x20);
    if ((cur[0] & 0xF0) != 0xF0) {
        return;
    }
    tag = cur[1];
    *(int32_t *)(seq + 0x14) = tag;
    if (tag == 0xFC && (*(int32_t *)(seq + 8) & 0x10000000)) {
        *(uint8_t **)(seq + 0x10) = *(uint8_t **)(seq + 0xC);
        cur = *(uint8_t **)(seq + 0x10);
        tag = cur[1];
        *(int32_t *)(seq + 0x14) = tag;
    }
    flags = *(int32_t *)(seq + 0x20);
    if ((flags & 0x04000000) && (flags & 0xFF) == tag) {
        cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
        if (cb != 0) {
            base = *(uint8_t **)(seq + 0xC);
            cb(display, tag | 0x04000000, *(int32_t *)(seq + 0x24));
            if (*(uint8_t **)(seq + 0xC) != base) {
                return;
            }
        }
    }
    cur += 2;
    cur = (uint8_t *)iEGSDisplayAnimateFromStream(cur + 2, (tag << 16) | *(int32_t *)(def + 4), owner, cur[1] | (cur[0] << 8));
    *(uint8_t **)(seq + 0x10) = cur;
    if (cur[1] != 0xFC) {
        return;
    }
    if ((*(int32_t *)(seq + 8) & 0x10000000) && --*(int32_t *)(seq + 0x2C) != 0) {
        if (*(int32_t *)(seq + 0x20) & 0x10000000) {
            cb = *(int32_t (**)(uint8_t *, int32_t, int32_t))(seq + 0x1C);
            if (cb != 0) {
                cb(display, 0x10000000, *(int32_t *)(seq + 0x24));
            }
        }
    } else {
        EGSDisplayHAStop(display, *(int16_t *)(seq + 4));
    }
}
