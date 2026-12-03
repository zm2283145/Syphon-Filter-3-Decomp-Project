/* SYSMovementInit: name by position from the SF2 prototype SYPHON.MAP. */
#include <stddef.h>
extern void *mMovementList;
extern int mMovementTeleportRequestCount;

void SYSMovementInit(void)
{
    mMovementList = NULL;
    mMovementTeleportRequestCount = 0;
}

