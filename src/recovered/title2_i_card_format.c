/* SF3 retail BIN/TITLE2.OVL +0x380C: iCardFormat. Ported from the SF2 recovered
 * src/recovered/title_overlay_round37.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iCardFormat(int proceed)
{
    extern uint8_t *mData;
    extern uint8_t iCardWaitForCompletion(void);
    extern void iCardDo(int);
    extern int MemCardFormat(int);
    extern int iCardCheckError(int);
    extern void iTitleRestart(void);
    extern uint8_t *mQueryData;
    extern void iQuery(void *, int, int, int);

    if (proceed) {
        iCardWaitForCompletion();
        iCardDo(0);
        if (iCardWaitForCompletion()) {
            if (iCardCheckError(MemCardFormat(0))) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                iCardDo(1);
            }
        } else if (*(int32_t *)(mData + 0x9A7C) == 6) {
            iTitleRestart();
            iQuery(*(void **)(mQueryData + 12), 1, 0, 0);
        }
    }
}
