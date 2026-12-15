int32_t iCardCheckError(int32_t error)
{
    extern TitleCardData *mData;
    extern char **mQueryData;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern uint8_t mSettingsExist;
    extern uint8_t USED_BLOCKS;
    extern void iOperationFlush(void);
    extern void iOperationPush(int32_t op);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*callback)(int32_t));
    extern void iCardWriteFile(int32_t go);
    extern void BEGIN_CARD_SAVE(int32_t go);
    extern void iCardFormat(int32_t go);
    void (*callback)(void);

    if (error == 0) {
        if (mData->queue.current >= mData->queue.end) {
            callback = mCardSuccessCallback;
            mCardFailedCallback = 0;
            if (callback) {
                mCardSuccessCallback = 0;
                callback();
            }
        }
        return 1;
    }
    switch (error) {
    case 3:
        mData->cardState = 6;
        break;
    case 1:
        mSettingsExist = 0;
        USED_BLOCKS = 0;
        mData->cardState = 1;
        break;
    case 2:
        mSettingsExist = 0;
        USED_BLOCKS = 0;
        mData->cardState = 2;
        break;
    case 7:
        mData->cardState = 5;
        break;
    case 4:
        mSettingsExist = 0;
        USED_BLOCKS = 0;
        mData->cardState = 4;
        break;
    case 5:
    case 6:
        break;
    default:
        mData->cardState = 2;
        break;
    }
    /* A pending failure callback takes precedence over the default prompt. */
    callback = mCardFailedCallback;
    if (callback) {
        mCardFailedCallback = 0;
        callback();
        return 0;
    }
    switch (error) {
    case 3:
        iOperationFlush();
        iOperationPush(TITLE_CARD_DIRECTORY);
        break;
    case 6:
        iQuery(mQueryData[error], 2, 0, iCardWriteFile);
        break;
    case 1:
    case 2:
    case 7:
        iTitleRestart();
        iQuery(mQueryData[error], 1, 0, 0);
        break;
    case 5:
        iQuery(mQueryData[error], 2, 0, BEGIN_CARD_SAVE);
        break;
    case 4:
        iQuery(mQueryData[error], 2, 0, iCardFormat);
        break;
    default:
        mData->cardState = 2;
        break;
    }
    return 0;
}
