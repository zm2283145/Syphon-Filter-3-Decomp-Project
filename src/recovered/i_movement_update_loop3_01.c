/* iMovementUpdateLoop3_01: ported from SF2 src/recovered/sf2_sweep_round2.c (sf_movement_friendly_update_80068F28, SF2 0x80068F28, 216 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the existing SF3 linker label at this address. */
#include "sf2/recovered.h"

/* Between iMovementUpdateLoop3_0 and iMovementUpdateLoop3_1: when any
 * movement-list gobj uses mode 5, re-run collision and translation for those
 * gobjs with the friendly face lists reverted. */
void iMovementUpdateLoop3_01(void)
{
    extern uint8_t *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(uint8_t *node, uint8_t *gobj);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(int32_t mode);
    uint8_t *p;
    uint8_t *scan;
    uint8_t found;
    uint8_t *gobj;
    uint8_t *next;

    scan = mMovementList;
    found = 0;
    while (scan != 0 && !found) {
        scan = *(uint8_t **)(scan + 0xC);
        if (scan[0x102] == 5) {
            found = 1;
        }
        scan = *(uint8_t **)(scan + 0x18C);
    }
    if (found) {
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
        p = mMovementList;
        while (p != 0) {
            gobj = *(uint8_t **)(p + 0xC);
            next = *(uint8_t **)(gobj + 0x18C);
            if (*(int32_t *)(gobj + 0x160) == 0 && gobj[0x102] == 5) {
                iMovementGobjUpdateCollisionAndTranslation(p, gobj);
            }
            p = next;
        }
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
    }
}
