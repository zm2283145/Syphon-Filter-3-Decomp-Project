#include "sf3/recovered.h"

void iSaveGame(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardGameFileTemplate[];
    extern int32_t gSaveBufferSize;
    extern void (*mCardSuccessCallback)(void);
    extern void SavePrepareMemoryCardSave(uint8_t *save);
    extern void iOperationPush(int32_t operation);
    extern void iSaveGameComplete(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardGameFileTemplate, 13);
        *(int32_t *)(mData + 0x9A84) = gSaveBufferSize;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iSaveGame;
        SavePrepareMemoryCardSave(mData + 4);
        iOperationPush(4);
        mCardSuccessCallback = iSaveGameComplete;
    }
}
