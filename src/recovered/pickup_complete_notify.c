#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800AB8E8); names from the SF2 SYPHON.MAP. */

/* Authored name: retail-only helper split out of the MAP's iPickupComplete; no SYPHON.MAP counterpart. */
void sf_pickup_complete_notify(uint8_t *gobj, int32_t arg)
{
    extern void (*gObjectInteractionCallback)(int32_t);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    if (gObjectInteractionCallback != 0)
        gObjectInteractionCallback(*(int16_t *)(gobj + 2));
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    LevelCheckObjectives(gobj, arg, 0);
}
