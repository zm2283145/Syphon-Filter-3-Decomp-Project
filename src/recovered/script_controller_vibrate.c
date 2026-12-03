#include "sf3/recovered.h"

/* SF3-only script command (between ssNpcRadarBlink and ssNpcSetAggression): controller vibration.
 * Function name is a guess; EGSDeviceControllerVibrate is the existing SF3 name of the callee. */
void ssControllerVibrate(void)
{
    EGSDeviceControllerVibrate(1, 0, 80, 1);
}