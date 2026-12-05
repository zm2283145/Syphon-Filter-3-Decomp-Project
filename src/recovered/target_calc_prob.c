/* TargetCalcProb: ported from SF2 src/recovered/sf2_sweep_round4.c (TargetCalcProb, SF2 0x8004B9FC, 1728 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin; SF3 shifts the character-info fields +0x18 (0xCC/0xD8/0xE0/0x204) and +0x38 (0x548-0x54C) and renumbers the weapon ids (0x13-0x17, 0x1C). Name from the existing SF3 linker label. */
#include "sf2/recovered.h"

/* Follows ResetProbTimers, as in the January 17 prototype map. Runs the
 * target's probability callbacks, updates the hit probability at +0x3E and
 * maintains the on-screen target marker. */
void TargetCalcProb(int32_t arg0) {
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })
    extern int32_t D_8011F0F0;
    extern int16_t taser_a[] __asm__("gTaserGobjID");
    extern uint8_t d6cc_a[] __asm__("D_8011F6CC");
    extern uint8_t radio_a[] __asm__("gPlayerRadioFlag");
    extern uint8_t multi_a[] __asm__("gMultiPlayerFlag");
    extern uint8_t *p1_a[] __asm__("gPlayerInfo");
    extern uint8_t *p2_a[] __asm__("sf_gPlayer2Info");
    extern uint8_t **gobjs_a[] __asm__("gGobjArray");
    extern uint8_t *info_a[] __asm__("gameObjectsInfo");
    extern int32_t a64c_a[] __asm__("D_8012A64C");
    extern int32_t d594_a[] __asm__("D_80138594");
    extern uint32_t gWeaponPickupAmmo[][9];
    extern void iTargetProbLos(uint8_t *);
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextRemoveString(int32_t);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern int32_t InterfaceAddMarker(int32_t, uint8_t *, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    uint8_t *g;
    uint8_t *p;
    uint8_t *t;
    uint8_t *c;
    int16_t i;
    int32_t old;
    int16_t v;
    int32_t w;
    int32_t f;
    int32_t m;
    int32_t k;
    void (*fn)(uint8_t *);

    g = gobjs_a[0][arg0];
    p = *(uint8_t **)(g + 0x14);
    if (*(int16_t *)(*(uint8_t **)(g + 0x18) + 8) <= 0 || taser_a[0] == arg0) {
        ResetProbTimers(p);
        *(int16_t *)p = -1;
        return;
    }
    if (*(int16_t *)p < 0) {
        ResetProbTimers(p);
        return;
    }
    t = gobjs_a[0][*(int16_t *)p];
    for (i = 0; i < 15; i++) {
        ((int16_t *)(p + 0x20))[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        fn = ((void (**)(uint8_t *))(p + 4))[i];
        if (fn == 0) {
            break;
        }
        fn(g);
    }
    if (g[0x26] == 2) {
        if (d6cc_a[0] != 0 || radio_a[0] != 0 || (*(int32_t *)(*(uint8_t **)(g + 0x1C) + 0xC) & 0xF) == 1
            || *(int32_t *)(*(uint8_t **)(*(uint8_t **)(p1_a[0] + 0x20) + 0xF8) + 0x134) == 0x11) {
            ResetProbTimers(p);
            *(int16_t *)(p + 0x3E) = 0;
            return;
        }
        if ((*(int32_t *)(*(uint8_t **)(g + 0x1C) + 4) & 1)
            && (*(int16_t *)(t + 2) == *(int16_t *)(p1_a[0] + 2) || (multi_a[0] != 0 && *(int16_t *)(t + 2) == *(int16_t *)(p2_a[0] + 2)))) {
            old = *(int16_t *)(p + 0x3E);
            iTargetProbLos(g);
            v = *(int16_t *)(p + 0x2E) * 2;
            *(int16_t *)(p + 0x3E) = v;
            if (OBJ_FLAG(t, 10) && v >= 100) {
                *(int16_t *)(p + 0x3E) = 99;
            }
            if (*(int16_t *)(p + 0x3E) > 0) {
                f = 0;
                if (g == p1_a[0] || g == p2_a[0]) {
                    k = *(int32_t *)(*(uint8_t **)(g + 0x20) + 0xE4);
                } else {
                    k = *(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F;
                }
                if (*(int16_t *)(p + 0x20) == 1000) {
                    *(int16_t *)(p + 0x3E) += 1000;
                }
                if (k == 0x1F || k == 0x20 || k == 0x18 || k == 0x1B) {
                    f = 1;
                }
                if (D_8011F0F0 == -1 || !TextIsStringShowing(D_8011F0F0)) {
                    if (!f) {
                        D_8011F0F0 = InterfaceAddMarker(a64c_a[0], t, d594_a[0], 8);
                    }
                } else if (f) {
                    TextRemoveString(D_8011F0F0);
                    D_8011F0F0 = -1;
                } else {
                    TextChangeStringDuration(D_8011F0F0, 8);
                }
                if (!OBJ_FLAG(g, 8)) {
                    CASRequestAction(*(int16_t *)(g + 2), 0x2B);
                }
                c = *(uint8_t **)(g + 0x1C);
                if (!(*(int32_t *)c & 0x800000)) {
                    *(int32_t *)c |= 0x10000;
                }
                *(int32_t *)(*(uint8_t **)(g + 0x1C) + 4) |= 2;
                return;
            }
            if (*(int16_t *)(p + 0x3E) < 0 && old >= 31) {
                *(int32_t *)(*(uint8_t **)(g + 0x1C) + 4) |= 4;
            }
            TextRemoveString(D_8011F0F0);
            *(int32_t *)*(uint8_t **)(g + 0x1C) &= ~0x10000;
            c = *(uint8_t **)(g + 0x1C);
            D_8011F0F0 = -1;
            *(int32_t *)(c + 4) &= ~2;
            return;
        }
    }
    if (g == p1_a[0] || g == p2_a[0]) {
        m = *(int32_t *)(*(uint8_t **)(g + 0x20) + 0xE4);
    } else {
        m = *(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F;
    }
    v = gWeaponPickupAmmo[m][3] & 0x3F;
    *(int16_t *)(p + 0x3E) = v;
    if (t == p1_a[0] || t == p2_a[0]) {
        if (*(int16_t *)(*(uint8_t **)(*(uint8_t **)(t + 8) + 0x1C) + 4) + *(int16_t *)(*(uint8_t **)(*(uint8_t **)(t + 8) + 0x1C) + 6) + *(int16_t *)(*(uint8_t **)(*(uint8_t **)(t + 8) + 0x1C) + 8) < 0x400) {
            *(int16_t *)(p + 0x3E) = v - 40;
        }
    }
    for (i = 0; i < 15; i++) {
        *(int16_t *)(p + 0x3E) += ((int16_t *)(p + 0x20))[i];
    }
    if (*(int16_t *)(p + 0x3E) < 0) {
        *(int16_t *)(p + 0x3E) = 0;
    }
    if (g == p1_a[0] || g == p2_a[0]) {
        c = *(uint8_t **)(g + 0x20);
        w = *(int32_t *)(c + 0xE4);
        if (w == 0x1D || w == 0x1E) {
            *(int16_t *)(p + 0x3E) = 0;
            return;
        }
        if (*(int16_t *)(p + 0x3E) < 15 && (*(int32_t *)p & 0x20000) && c[0x580] != 0 && ((gWeaponPickupAmmo[w][0] >> 27) & 7) == 1) {
            *(int16_t *)(p + 0x3E) = 15;
        }
    }
#undef OBJ_FLAG
}
