#include "sf3/recovered.h"

void iLoadGame(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern int32_t gSaveBufferSize;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern void iOperationPush(int32_t operation);
    extern void iLoadGameComplete(void);
    extern void iTitleQueryString106(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9A84) = gSaveBufferSize;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iLoadGame;
        iOperationPush(2);
        mCardSuccessCallback = iLoadGameComplete;
        mCardFailedCallback = iTitleQueryString106;
    }
}
