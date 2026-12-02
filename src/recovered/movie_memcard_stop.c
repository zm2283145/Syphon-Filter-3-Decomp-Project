#include "sf3/recovered.h"

extern volatile int32_t movieCardSyncPending[];
extern void movieCardSetEvent(int32_t event, void *callback);
extern void movieCardStopCore(void);

void MemCardStop(void)
{
    while (movieCardSyncPending[0] != 0) {
    }
    movieCardSetEvent(7, 0);
    movieCardStopCore();
}
