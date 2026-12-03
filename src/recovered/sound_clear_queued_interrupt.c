#include "sf3/recovered.h"

void iSndQueueXACB(void);

void SysSoundClearQueuedInterrupt(void)
{
    EGSDisplayQueueInterrupt((SfAddress)iSndQueueXACB, 0, 0);
}
