/* iMovementUpdateLoop1_0: ported from SF2 src/recovered/sf2_sweep_round4.c (iMovementUpdateLoop1_0, SF2 0x80068C38, 220 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin and the existing SF3 linker label. */
#include "sf2/recovered.h"

/* Called by MovementUpdateBeforeDisplay. Animates every gobj on the movement
 * list and finishes a climb-down once its orientation exceeds 0x400. */
void iMovementUpdateLoop1_0(void) {
    extern uint8_t *mMovementList;
    extern void iPlayerClimbDownResetOrientationCallback(uint8_t *);
    uint8_t *n;
    uint8_t *o;
    uint8_t *next;
    uint8_t *h;
    int32_t a;

    n = mMovementList;
    while (n != 0) {
        o = *(uint8_t **)(n + 0xC);
        next = *(uint8_t **)(o + 0x18C);
        EGSDisplayRequestAnimateHMD(*(SfDisplayHmdRequestView **)(n + 8));
        *(int32_t *)(o + 0x104) &= ~0x800;
        h = *(uint8_t **)(o + 0x158);
        if (h != 0 && (*(int32_t *)(h + 0x40) & 0x10)) {
            a = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(n + 8) + 0x24) + 0x72);
            if ((a < 0 ? -a : a) > 0x400) {
                iPlayerClimbDownResetOrientationCallback(n);
                *(int32_t *)(h + 0x40) &= ~0x10;
            }
        }
        n = next;
    }
}
