/* NPCDoShootingSchedule: ported from SF2 src/recovered/sf2_sweep_round4.c (NPCDoShootingSchedule, SF2 0x80084354, 1044 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin. */
#include "sf2/recovered.h"

/* Ends at NPCProcessLos, as NPCDoShootingSchedule does in the January 17
 * prototype map. Steps through the five-entry shooting schedule and asks the
 * first eligible NPC to take a shot through func_80083DA8. */
void NPCDoShootingSchedule(void) {
    typedef struct { uint16_t lo : 5; uint16_t hi : 11; } Cnt5_;
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })
    typedef struct { int32_t a; int32_t b; } Pair_;
    extern uint8_t D_8011F844;
    extern int16_t aimID;
    extern int32_t D_801348DC[];
    extern int16_t taser_a[] __asm__("gTaserGobjID");
    extern uint8_t d6cc_a[] __asm__("D_8011F6CC");
    extern uint8_t radio_a[] __asm__("gPlayerRadioFlag");
    extern uint8_t multi_a[] __asm__("gMultiPlayerFlag");
    extern uint8_t *p1_a[] __asm__("gPlayerInfo");
    extern uint8_t *p2_a[] __asm__("sf_gPlayer2Info");
    extern uint32_t tick_a[] __asm__("gExeTick");
    extern uint8_t **gobjs_a[] __asm__("gGobjArray");
    extern uint8_t *info_a[] __asm__("gameObjectsInfo");
    extern void func_80083DA8(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    int32_t i;
    int32_t id;
    uint8_t *g;
    uint8_t *c;
    uint8_t *p;
    int32_t k;
    int16_t h;
    uint8_t *q;
    int32_t n;
    Pair_ s;

    for (i = 4; i != -1; i--) {
        if (++D_8011F844 >= 5) {
            D_8011F844 = 0;
        }
        id = D_801348DC[D_8011F844];
        if (id < 0) {
            continue;
        }
        g = gobjs_a[0][id];
        c = *(uint8_t **)(g + 0x1C);
        if ((**(int16_t **)(g + 0x14) >= 0 || (*(int32_t *)c & 0x01000000) || *(int16_t *)(g + 2) == taser_a[0])
            && !(*(int32_t *)(c + 0xC) & 0x2000)
            && (*(uint16_t *)(info_a[0] + *(int16_t *)(g + 2) * 0x4C + 0x24) & 0x3F)
            && (*(int32_t *)(c + 0xC) & 0xF) != 1) {
            s = *(Pair_ *)c;
            if ((*(int32_t *)c & 0x800)
                && (*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 0x40000)
                && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x30) == 0
                && *(uint8_t *)(*(uint8_t **)(g + 0x10) + 0xC) != 0xC
                && (p = *(uint8_t **)(g + 0x14), *(int16_t *)(p + 0x3E) > 0 || *(int16_t *)(p + 0x42) >= 0
                    || (k = *(int32_t *)(*(uint8_t **)(g + 0x1C) + 0xC) & 0xF) == 3 || (k == 2 && (*(int32_t *)p & 0x20000))
                    || (**(int32_t **)(g + 0x1C) & 0x01000000) || tick_a[0] - *(uint32_t *)(p + 0xDC) < 0x28)) {
                if (((Cnt5_ *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x26))->lo > 0
                    && (!(s.a & 0x400) || id == aimID)) {
                    q = *(uint8_t **)(g + 0x14);
                    h = *(int16_t *)q;
                    if (h < 0 || h == *(int16_t *)(q + 0x40)) {
                        if ((d6cc_a[0] == 0 && radio_a[0] == 0)
                            || (h != *(int16_t *)(p1_a[0] + 2) && (multi_a[0] == 0 || h != *(int16_t *)(p2_a[0] + 2)))
                            || (*(int32_t *)(c + 0xC) & 0xF) == 3) {
                            func_80083DA8(g, *(int16_t *)(c + 0xE));
                        }
                    }
                }
            } else if (OBJ_FLAG(g, 8) && !(*(int32_t *)(c + 4) & 2)) {
                CASRequestAction(*(int16_t *)(g + 2), 0x2D);
            }
            return;
        }
        if (OBJ_FLAG(g, 8)) {
            CASRequestAction(*(int16_t *)(g + 2), 0x2D);
        }
    }
#undef OBJ_FLAG
}
