/* SF3 retail BIN/TITLE2.OVL +0x3088. Name is a guess: prepares the memory-card file
 * operation (name template, size 256, block 512, retry callback = itself) and queues
 * operation 2 with its completion/failure handlers. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t title2SaveName_80150ED4[];
extern void *title2OperationDone_8015CCDC;
extern void *title2OperationFail_8015CCE0;
extern void iOperationPush(int32_t operation);
extern void Title2LoadSettingsComplete(void);
extern void Title2ShowQuery_2CD4(void);
extern void *memcpy(void *destination, const void *source, uint32_t size);

void Title2StartCardOperation_3088(int32_t start)
{
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, title2SaveName_80150ED4, 21);
        *(int32_t *)(mData + 0x9A84) = 256;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = Title2StartCardOperation_3088;
        iOperationPush(2);
        title2OperationDone_8015CCDC = Title2LoadSettingsComplete;
        title2OperationFail_8015CCE0 = Title2ShowQuery_2CD4;
    }
}

