#include "sf3/recovered.h"

extern int32_t iCardWaitForCompletion(void);
extern void iTitlePushMode(int);
extern void iOperationPush(int);
extern void iTitleOpenWindowB(void);
extern void (*mCardFailedCallback)(void);
extern void iTitleRestart(void);

void iCardWriteFile(int ready)
{
    if (ready) {
        iCardWaitForCompletion();
        iTitlePushMode(5);
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iTitleOpenWindowB;
    } else {
        iTitleRestart();
    }
}
