#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_sys_scenery_update.c; names from the SF2 SYPHON.MAP. */

void SysSceneryUpdate(uint32_t scenery)
{
    SysPostMessage(9, 5, scenery & 0xffff, scenery & 0xffff, 0, 0, 0, 0);
    EGSDisplayQueueInterrupt((SfAddress)SysSceneryUpdate, 1, scenery);
}
