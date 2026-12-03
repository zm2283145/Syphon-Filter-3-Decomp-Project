/* SF3 retail BIN/TITLE2.OVL +0x2C08. Name is a guess: memory-card operation check; on
 * failure retries through the stored callback up to ten times, then restarts the title
 * and shows the card query. Returns 1 when the operation succeeded. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern uint8_t *mQueryData;
extern int32_t Title2Native_80101E50(uint8_t *a, uint8_t *b, int32_t c);
extern void iOperationFlush(void);
extern void iTitleRestart(void);
extern void iQuery(void *text, int32_t a, int32_t b, int32_t c);

int32_t Title2CardCheck_2C08(void)
{
    void (*retry)(int32_t);
    if (!Title2Native_80101E50(mData + 4, mData + 0x4004, *(int32_t *)(mData + 0x9A84))) {
        return 1;
    }
    iOperationFlush();
    if (++*(int32_t *)(mData + 0x9A80) < 10) {
        retry = *(void (**)(int32_t))(mData + 0x9A8C);
        if (retry) {
            retry(1);
            return 0;
        }
    }
    iTitleRestart();
    iQuery(*(void **)(mQueryData + 8), 1, 0, 0);
    return 0;
}
