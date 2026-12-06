/* SF3 retail BIN/TITLE.OVL +0x2B08..+0x2D98: iCardCheckError (656 bytes); its .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* iCardCheckError: memory-card error dispatcher; returns 1 when the error is 0 (operation done), else records the card state and shows the error's query (or runs the pending failure callback) and returns 0. */
int32_t iCardCheckError(int32_t err)
{
    extern uint8_t *mData;
    extern char **mQueryData;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern uint8_t mSettingsExist;
    extern uint8_t D_80158DC0;
    extern void iOperationFlush(void);
    extern void iOperationPush(int32_t op);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(int32_t));
    extern void iCardWriteFile(int32_t go);
    extern void TitleFunction_02954(int32_t go);
    extern void iCardFormat(int32_t go);
    void (*cb)(void);

    if (err == 0) {
        if (*(int16_t *)(mData + 0x9A50) >= *(int16_t *)(mData + 0x9A52)) {
            cb = mCardSuccessCallback;
            mCardFailedCallback = 0;
            if (cb) {
                mCardSuccessCallback = 0;
                cb();
            }
        }
        return 1;
    }
    switch (err) {
    case 3:
        *(int32_t *)(mData + 0x9A7C) = 6;
        break;
    case 1:
        mSettingsExist = 0;
        D_80158DC0 = 0;
        *(int32_t *)(mData + 0x9A7C) = 1;
        break;
    case 2:
        mSettingsExist = 0;
        D_80158DC0 = 0;
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    case 7:
        *(int32_t *)(mData + 0x9A7C) = 5;
        break;
    case 4:
        mSettingsExist = 0;
        D_80158DC0 = 0;
        *(int32_t *)(mData + 0x9A7C) = 4;
        break;
    case 5:
    case 6:
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    cb = mCardFailedCallback;
    if (cb) {
        mCardFailedCallback = 0;
        cb();
        return 0;
    }
    switch (err) {
    case 3:
        iOperationFlush();
        iOperationPush(1);
        break;
    case 6:
        iQuery(mQueryData[err], 2, 0, iCardWriteFile);
        break;
    case 1:
    case 2:
    case 7:
        iTitleRestart();
        iQuery(mQueryData[err], 1, 0, 0);
        break;
    case 5:
        iQuery(mQueryData[err], 2, 0, TitleFunction_02954);
        break;
    case 4:
        iQuery(mQueryData[err], 2, 0, iCardFormat);
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    return 0;
}
