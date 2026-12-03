#include "sf3/script.h"

/* ssSceneryId is the SF2 prototype SYPHON.MAP name of the counterpart global. */
extern int16_t ssSceneryId;

void ssSceneryOp(uint16_t operation, uint32_t value)
{
    if (ssSceneryId >= 0) {
        SysPostMessage(15, 2, (operation << 12) | value, ssSceneryId, 0, 0, 0, 0);
    }
}
