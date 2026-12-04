/* EGSDisplayAddPoly: name from the SF2 prototype SYPHON.MAP; same shape as EGSDisplayAddChar on the poly list (+0x98). */
#include "sf3/recovered.h"
extern int EGSListIsValidMember(SfAddress list, SfAddress node);

int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *polygon)
{
    uint32_t result = *(SfAddress *)(uintptr_t)polygon;
    SfAddress *object = (SfAddress *)(uintptr_t)polygon;

    if (result != 0 &&
        (result = (uint8_t)EGSListIsValidMember(*(SfAddress *)(display + 0x98), result)) != 0)
        return result;

    *object = EGSListAdd((SfAddress *)(display + 0x98), (SfAddress)(uintptr_t)object);
    return 0;
}
