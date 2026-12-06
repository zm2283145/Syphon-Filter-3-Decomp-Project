/* SF3 retail BIN/TITLE2.OVL +0x4124..+0x44D0: Title2Function_04124 (940 bytes); the assembler pads its .text to 944 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_04124: TITLE2 memory-card completion handler (counterpart of TITLE TitleFunction_0316C). Renamed labels: Title2Function_03F3C->sf_func_8014F5EC, iLoadSettings->Title2StartCardOperation_3088. */
void Title2Function_04124(void)
{
    extern uint8_t *mData;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern uint8_t mSettingsExist;
    extern void (*mCardFailedCallback)(void);
    extern int32_t MemCardSync(int32_t mode, uint32_t *cmd, int32_t *result);
    extern uint32_t iOperationPop(void);
    extern void Title2Function_03D3C(uint32_t op);
    extern void iTitleRestart(void);
    extern int32_t iCardCheckError(int32_t err);
    extern void iTitlePopMode(void);
    extern void sf_func_8014F5EC(void);
    extern void Title2StartCardOperation_3088(int32_t a);
    extern void iOperationFlush(void);
    uint32_t cmd;
    int32_t result;
    int32_t state;

    switch (MemCardSync(1, &cmd, &result)) {
    case 0:
        break;
    case -1:
        if (mTitleMode == 1 && mQueryType != 4)
            break;
        if (mTitleMode != 4 && mTitleMode != 7
            && *(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)) {
            *(int32_t *)(mData + 0x9A80) = 0;
            Title2Function_03D3C(iOperationPop());
        } else {
            if (mTitleMode == 5)
                (*(int32_t *)(mData + 0x9A80))++;
            Title2Function_03D3C(0);
        }
        break;
    case 1:
        if (mTitleMode == 1 && mQueryType == 4
            && !(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
            iTitlePopMode();
        switch (cmd) {
        case 1:
            if (result == 3) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                Title2Function_03D3C(1);
            } else if (result == 1) {
                if (*(int32_t *)(mData + 0x9A7C) != 1) {
                    *(int32_t *)(mData + 0x9A7C) = 1;
                    iTitleRestart();
                }
            } else {
                state = *(int32_t *)(mData + 0x9A7C);
                if (state == 0) {
                    iCardCheckError(result);
                    if (mTitleMode == 5
                        && !(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
                        iTitlePopMode();
                } else if (state == 6)
                    Title2Function_03D3C(1);
            }
            break;
        case 2:
            if (result == 3 || iCardCheckError(result)) {
                if (*(int32_t *)(mData + 0x9A7C) == 6) {
                    sf_func_8014F5EC();
                    if (mSettingsExist && (mTitleMode == 0 || mTitleMode == 15))
                        Title2StartCardOperation_3088(1);
                }
            }
            break;
        case 3:
            if (*(int32_t *)(mData + 0x9A7C) == 6)
                mCardFailedCallback = iOperationFlush;
        case 4:
            iCardCheckError(result);
            break;
        }
        break;
    }
}
