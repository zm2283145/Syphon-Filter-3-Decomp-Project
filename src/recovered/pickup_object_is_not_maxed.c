#include "sf3/recovered.h"

/* PickupObjectIsNotMaxed: SYPHON.MAP name (SF2 counterpart between iPickupHandleMatchedWeaponID and iPickupUpdateData; same calls PickupSetDataIDs, iPickupHandleMatchedWeaponID, WeaponHasMaxAmmo, StringTakeObjectMsg, iPickupObjectTakenMsg). SF3 drops SF2's SysPostMessage, takes the 600-unit armour check message type 36 and finishes with sf_pickup_complete_notify. result is set after the first StringTakeObjectMsg call to keep retail's scheduling. */

typedef struct SfWeaponPickupView {
    uint8_t ammo_00;
    uint8_t pad_01[2];
    uint8_t clips_03;
    uint8_t pad_04[12];
    uint8_t message_10;
    uint8_t pad_11[19];
} SfWeaponPickupView;

extern int32_t mScriptedCamInUse;
extern SfWeaponPickupView gWeaponPickupAmmo[];
extern int32_t iPickupHandleMatchedWeaponID(int32_t id, int32_t weapon);
extern uint8_t WeaponHasMaxAmmo(uint8_t *gobj, int32_t weapon);
extern void iPickupObjectTakenMsg(int32_t id, SfAddress msg, int32_t type);
extern void sf_pickup_complete_notify(uint8_t *, int32_t);

uint8_t PickupObjectIsNotMaxed(int32_t id, int32_t pickupId)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *pickup = (uint8_t *)gGobjArray[pickupId];
    uint16_t item;
    uint16_t weapon_;
    SfAddress msg = 0;
    uint8_t result = 1;
    int32_t weapon;
    int32_t match;

    if (mScriptedCamInUse != 0 || *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0) {
        return 0;
    }
    PickupSetDataIDs(pickup[1], &item, &weapon_);
    weapon = (int16_t)weapon_;
    match = iPickupHandleMatchedWeaponID(id, weapon);
    if (match != 0 && WeaponHasMaxAmmo(gobj, match)) {
        StringTakeObjectMsg(id, &msg, gWeaponPickupAmmo[weapon].ammo_00 * ((gWeaponPickupAmmo[weapon].clips_03 & 7) + 1),
                            gWeaponPickupAmmo[weapon].message_10, 3);
        result = 0;
    }
    if ((int16_t)item == 1 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 6) >= 600) {
        StringTakeObjectMsg(id, &msg, 1, 36, 3);
        result = 0;
    }
    if (result == 0) {
        iPickupObjectTakenMsg(id, msg, 40);
        sf_pickup_complete_notify(pickup, gameObjectsInfo[*(int16_t *)(pickup + 2) * 76 + 42]);
    }
    return result;
}
