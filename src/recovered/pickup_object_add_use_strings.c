#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800AB6F8); names from the SF2 SYPHON.MAP. */

void PickupObjectAddUseStrings(uint8_t *use, uint8_t *gobj, int32_t arg2, uint32_t packed)
{
    extern uint8_t gWeaponInfo[];
    extern int16_t mPickupTable[];
    extern void UseAddUseString(uint8_t *, uint8_t *, int32_t);
    extern int32_t iPickupObjectDetermineAmmo(uint8_t *, uint8_t *, int32_t, int32_t, int32_t);
    extern void PickupObjectSet(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    int16_t item, weapon;
    int32_t ammo;
    PickupSetDataIDs((uint8_t)packed, (uint16_t *)&item, (uint16_t *)&weapon);
    ammo = 0;
    if (weapon != 0) {
        UseAddUseString(use, gobj, gWeaponInfo[weapon * 0x24 + 0x1C]);
        ammo = iPickupObjectDetermineAmmo(use, gobj, 0x48, arg2, weapon);
    }
    if (item != 0)
        UseAddUseString(use, gobj, mPickupTable[item]);
    PickupObjectSet(use, *(int16_t *)(gobj + 2), item, weapon, ammo, 1);
}
