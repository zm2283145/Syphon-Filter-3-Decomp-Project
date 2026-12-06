/* SF3 retail BIN/TITLE.OVL +0x316C..+0x3480: TitleFunction_0316C (788 bytes); the assembler pads its .text to 800 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_0316C (SF2 twin title_03E84): memory-card completion handler - polls MemCardSync, pops back on errors, and per card command handles the directory read, file read (reloading the file list and settings), write and the rest through iCardCheckError. Renamed labels: func_801430A8->func_801478A8, func_8014F5EC->sf_func_8014F5EC, title_03AB0->TitleFunction_02D98. */
/* TitleFunction_0316C: Memory-card completion handler: polls MemCardSync; on an error result pops back (TitleFunction_02D98) depending on the title mode and operation depth; on completion pops the title mode for a finished query, then per card command handles the directory read (state 6 / restart / error), the file read (reloading the file list and settings), the write (failure callback) and the remaining commands through iCardCheckError. */
void TitleFunction_0316C(void)
{
    extern uint8_t *mData;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern uint8_t mSettingsExist;
    extern void (*mCardFailedCallback)(void);
    extern int32_t MemCardSync(int32_t mode, uint32_t *cmd, int32_t *result);
    extern uint32_t iOperationPop(void);
    extern void TitleFunction_02D98(uint32_t op);
    extern void iTitleRestart(void);
    extern int32_t iCardCheckError(int32_t err);
    extern void iTitlePopMode(void);
    extern void sf_func_8014F5EC(void);
    extern void iLoadSettings(int32_t a);
    extern void func_801478A8(void);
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
            TitleFunction_02D98(iOperationPop());
        } else
            TitleFunction_02D98(0);
        break;
    case 1:
        if (mTitleMode == 1 && mQueryType == 4
            && !(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
            iTitlePopMode();
        switch (cmd) {
        case 1:
            if (result == 3) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                TitleFunction_02D98(1);
            } else if (result == 1) {
                if (*(int32_t *)(mData + 0x9A7C) != 1) {
                    *(int32_t *)(mData + 0x9A7C) = 1;
                    iTitleRestart();
                }
            } else {
                state = *(int32_t *)(mData + 0x9A7C);
                if (state == 0)
                    iCardCheckError(result);
                else if (state == 6)
                    TitleFunction_02D98(1);
            }
            break;
        case 2:
            if (result == 3 || iCardCheckError(result)) {
                if (*(int32_t *)(mData + 0x9A7C) == 6) {
                    sf_func_8014F5EC();
                    if (mSettingsExist && mTitleMode == 0)
                        iLoadSettings(1);
                    func_801478A8();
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
