#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800AC890); names from the SF2 SYPHON.MAP. */

void iPickupAutomaticActionMsgHandler(uint8_t *use, uint8_t *gobj, int32_t arg, int32_t arg3)
{
    typedef struct { int32_t model; uint8_t pad[0x48]; } SfInfo;
    typedef struct { int32_t a; uint8_t *flags; uint8_t pad[0xC]; } SfModelInfo;
    extern uint8_t *gameObjectsInfo_far[];
    extern SfModelInfo *gameObjectsModelInfo_far[];
    extern int32_t iPickupObjectDetermineAmmo(uint8_t *, uint8_t *, int32_t, int32_t, int32_t);
    extern void PickupObjectSet(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern uint8_t PickupObjectTake(uint8_t *, int32_t);
    extern void iPickupComplete(uint8_t *, int32_t);
    int16_t item, weapon;
    PickupSetDataIDs(gobj[1], (uint16_t *)&item, (uint16_t *)&weapon);
    PickupObjectSet(use, *(int16_t *)(gobj + 2), item, weapon, iPickupObjectDetermineAmmo(use, gobj, 0x47, arg3, weapon), 0);
    if (PickupObjectTake(use, 0)) {
        iPickupComplete(gobj, arg);
        if (*gameObjectsModelInfo_far[0][((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].model].flags != 0)
            *(uint8_t *)(*(uint8_t **)(gobj + 8) + 8) |= 8;
    } else
        SysPostMessage(9, 4, (uint32_t)use, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
}
