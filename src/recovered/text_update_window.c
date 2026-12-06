/* SF3 MAIN 0x800AA808: ported from SF2 src/recovered/sf2_sweep_round14.c (sf_func_800A7BD4) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: func_800A8798->func_800AB3CC. */
#include "sf2/recovered.h"

/* iTextUpdateWindow: Text window string ticker: walks a window's string list (or the persistent list), scrolls lines when earlier strings expire, deletes expired strings and removes empty windows, animates strings on/off, and returns the earliest pending deadline; then clamps the window scroll and runs or frees the window background. */
uint32_t iTextUpdateWindow(SfTextWindowView *win) {
    extern void iTextAnimateStringOn(uint8_t *node);
    extern void func_800AB3CC(uint8_t *node);
    extern void iRunWindowBackground(SfTextWindowView *window);
    SfListNode *prev;
    uint8_t *s;
    uint16_t *p;
    uint8_t *g;
    int32_t i;
    /* register hints: retail keeps the list cursor in s4 and the scroll total in s5 */
    register int32_t scroll __asm__("$21");
    register SfListNode *node __asm__("$20");
    int32_t step;
    int32_t dt;
    int32_t n;
    int32_t h;
    uint32_t result;
    uint32_t count;
    uint32_t dl;
    uint32_t tick;
    auto inline int32_t duration(uint8_t *t, uint32_t c);
    auto inline int32_t duration(uint8_t *t, uint32_t c) { return (int32_t)(c << 12) / *(uint16_t *)(t + 0x16) + 8; }

    result = -1;
    if (win != 0) {
        node = (SfListNode *)win->strings;
    } else {
        node = (SfListNode *)mPersistentText;
    }
    scroll = 0;
    if (node != 0) {
        do {
            s = (uint8_t *)node->value;
            if (s[0x14] & 0x10) {
                if (*(uint32_t *)(s + 8) < 0xFFFFFFFF) {
                    *(uint32_t *)(s + 8) += 1;
                }
                goto next;
            }
            if (win != 0 && scroll != 0) {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    g = *(uint8_t **)s;
                    i = 0;
                    if (i < *(uint16_t *)(s + 0xC)) {
                        p = (uint16_t *)(g + 0xA);
                        do {
                        if (!(win->flags & 0x20)) {
                            *p -= scroll;
                        } else {
                            *p += scroll;
                        }
                            i++;
                            p += 8;
                        } while (i < *(uint16_t *)(s + 0xC));
                    }
                }
                s = (uint8_t *)node->value;
            }
            step = 8;
            dl = *(uint32_t *)(s + 8);
            tick = gSystemTick[0];
            if (tick >= dl) {
                dt = tick - dl;
                if (win != 0 && (win->flags & 0x10)) {
                    step = 6;
                }
                h = s[0x13];
                if (step >= 9) {
                    n = step / 9 + 1;
                    if (8 - step / n < dt) {
                        scroll += n * h;
                    }
                } else if (8 - step < dt) {
                    scroll += h;
                }
                if (dt >= 8) {
                    iTextDeleteString((SfTextStringView *)s);
                    prev = node;
                    node = (SfListNode *)node->next;
                    if (win != 0) {
                        win->unknown_07 -= step * h;
                        EGSListRemove(&win->strings, prev);
                        if (win->strings == 0 && win->background == 0) {
                            iTextRemoveWindow(win);
                        }
                    } else {
                        EGSListRemove(&mPersistentText, prev);
                    }
                    continue;
                }
                iTextAnimateStringOff(s);
                result = 0;
            } else {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    count = *(uint16_t *)(s + 0xC);
                    if (*(uint32_t *)(s + 4) + duration(s, count) >= gSystemTick[0]) {
                        iTextAnimateStringOn(s);
                        result = 0;
                    } else if ((*(uint32_t *)(s + 0x10) & 0xFFFFFF) !=
                               (*(uint32_t *)(*(uint8_t **)s + count * 16 - 0xC) & 0xFFFFFF)) {
                        func_800AB3CC(s);
                        result = 0;
                    } else if (*(uint32_t *)(s + 8) < result) {
                        result = *(uint32_t *)(s + 8);
                    }
                }
            }
        next:
            node = (SfListNode *)node->next;
        } while (node != 0);
    }
    if (win != 0) {
        if ((int8_t)(win->unknown_07 += scroll) < 0) {
            win->unknown_07 = 0;
        }
        if (win->strings == 0 && (int8_t)win->unknown_07 != 0) {
            win->unknown_07 = 0;
        }
        if (win->background != 0) {
            if (win->strings != 0 && (win->flags & 2)) {
                iRunWindowBackground(win);
                return result;
            }
            if (*(uint32_t *)win->background != 0) {
                EGSDisplayDeletePoly(gTextCamera, (uint8_t *)win->background);
            }
        }
    }
    return result;
}
