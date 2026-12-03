#include "sf3/recovered.h"

void iCardFormat(int proceed)
{
    extern uint8_t *mData;
    extern void iCardDo(int);
    extern int MemCardFormat(int);
    extern int iCardCheckError(int);
    extern void iTitleRestart(void);
    extern uint8_t *mQueryData;
    extern void iQuery(void *, int, int, int);

    if (proceed) {
        iCardWaitForCompletion();
        iCardDo(0);
        if ((uint8_t)iCardWaitForCompletion()) {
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
