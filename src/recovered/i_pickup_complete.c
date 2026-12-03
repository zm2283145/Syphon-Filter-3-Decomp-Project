#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800AB96C); names from the SF2 SYPHON.MAP. */

/* Adapted from the SF2 repository source (src/recovered/pickup_complete.c); name from the SF2 SYPHON.MAP.
 * SF3 drops SF2's gSysInfo == 20 check: the re-activation timer is queued in multiplayer only. */
void iPickupComplete(uint8_t *gobj, int32_t arg)
{
    extern uint8_t gMultiPlayerFlag_far[];
    extern void UseObjReactivate();
    extern void SysExeTickQueueTimer(SfAddress, int32_t, uint8_t *);
    extern void sf_pickup_complete_notify(uint8_t *, int32_t);
    uint16_t bit6, data_id;
    gobj[0] |= 0x20;
    sf_pickup_complete_notify(gobj, arg);
    PickupSetDataIDs(gobj[1], &bit6, &data_id);
    if (gMultiPlayerFlag_far[0] != 0)
        SysExeTickQueueTimer((SfAddress)UseObjReactivate, 600, gobj);
}