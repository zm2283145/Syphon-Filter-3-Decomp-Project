#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800ABB68); names from the SF2 SYPHON.MAP. */

void PickupItemFromCrateComplete(uint8_t *use, int32_t index, int32_t arg)
{
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iPickupEquipSound(uint8_t *);
    extern void iPickupComplete(uint8_t *, int32_t);
    extern void UseObject(uint8_t *, uint8_t *);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    uint8_t *info;
    int32_t t, v;
    if (!(gobj[0] & 0x20)) {
        info = gameObjectsInfo_far[0];
        t = *(int16_t *)(info + *(int16_t *)(gobj + 2) * 0x4C + 0x48);
        if (t != -1)
            v = info[t * 0x4C + 0x2A];
        else
            v = -1;
        if (v != 73)
            iPickupEquipSound(gobj);
        iPickupComplete(gobj, arg);
        UseObject(use, gobj);
    }
}
