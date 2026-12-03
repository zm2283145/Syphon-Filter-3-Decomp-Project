#include "sf3/recovered.h"

/* gMultiPlayerFlag and gUseMsgs are SF2 prototype SYPHON.MAP counterpart
 * names (SF2 reads gUseMsgs+0x1e0). The marker word name is a guess. */
extern uint8_t gMultiPlayerFlag;
extern SfAddress gFlakJacketMarker;
extern SfAddress gUseMsgs[];

void InterfaceAddMarker(SfAddress marker, SfAddress gobj, SfAddress message, uint32_t time);

void DamageShowFlakJacketMsg(uint32_t index)
{
    if (!gMultiPlayerFlag) {
        InterfaceAddMarker(gFlakJacketMarker, gGobjArray[index], gUseMsgs[0x78], 40);
    }
}
