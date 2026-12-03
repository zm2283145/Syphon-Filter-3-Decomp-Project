#include "sf3/recovered.h"

/* mShadowRequestList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress mShadowRequestList;

void ShadowRequestDraw(uint32_t request)
{
    EGSListAdd(&mShadowRequestList, request);
}
