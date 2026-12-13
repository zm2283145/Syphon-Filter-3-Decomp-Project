#include "sf3/recovered.h"

/* PickupObjectTake: SYPHON.MAP name (SF2 counterpart 0x800A6DA4; SF1 0x8008CF8C). Takes every pending pickup slot of the taker's pickup list (player 1, player 2 in multiplayer, or the shared record, as in iPickupObjectTakenMsg): automatic slots, or with manual set the slots whose object is not flagged in use. Weapons the taker owns get ammunition (or the maxed message), new weapons are added (moving matching ammunition first when the weapon transfers), flak jackets give +250 armour capped at 600 (a full 600 when the pickup stays), crate pickups are completed for manual takes, consumed slots are removed and the equip sound timer is queued. Own SF3 C reconstruction; two forced constructs (see FORCED comments). */

typedef struct SfPickupAmmoView {
    uint8_t ammo_00;
    uint8_t pad_01[2];
    uint8_t clips_03;
    unsigned :6, transfer_04:1, :1, ammoType_04:6, :18;
    uint8_t pad_08[8];
    uint8_t message_10;
    uint8_t pad_11[19];
} SfPickupAmmoView;

typedef struct SfPickupData {
    int32_t count;
    int16_t ref[10];
    int16_t amount[10];
    uint8_t weapon[10];
    uint8_t kind[10];
    uint8_t manualOnly[10];
} SfPickupData;

extern int32_t mScriptedCamInUse;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
extern uint8_t gOtherPlayerInfo[] __asm__("gPlayerCameraArray+0x3538");
extern SfPickupAmmoView gWeaponPickupAmmo[];
extern int32_t iPickupHandleMatchedWeaponID(int32_t id, int32_t weapon);
extern uint8_t WeaponHasMaxAmmo(uint8_t *gobj, int32_t weapon);
extern int32_t WeaponAddAmmo(uint8_t *gobj, int32_t weapon, int32_t amount);
extern void WeaponTransferAmmo(uint8_t *gobj, int32_t from, int32_t to);
extern void WeaponAdd(uint8_t *gobj, int32_t weapon, int32_t amount);
extern void StringTakeObjectMsg(uint32_t unused, SfAddress *out, int32_t count, int32_t type, int32_t index);
extern void iPickupObjectTakenMsg(int32_t id, SfAddress msg, int32_t slot);
extern void iPickupUpdateData(uint8_t *data, int32_t index);
extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
extern void iPickupEquipSound(uint8_t *gobj);
extern void SF3FOG_Arena1PlayPlayerCue(uint8_t *gobj, int32_t cue);
extern void PickupItemFromCrateComplete(int32_t id, int32_t index, int32_t arg);

#define PT_BIT(base, n) ({                                  \
        uint32_t *bits_ = (uint32_t *)(base);               \
        int32_t index_ = (n);                               \
        int32_t word_;                                      \
        uint32_t mask_;                                     \
        uint32_t tag_ = (uint32_t)bits_ & 3;                \
        if (tag_) {                                         \
            index_ += tag_ << 3;                            \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u);    \
        }                                                   \
        word_ = index_ >> 5;                                \
        mask_ = 1 << (index_ & 31);                         \
        bits_[word_] & mask_; })

uint8_t PickupObjectTake(int32_t id, uint8_t manual)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    SfPickupData *data;
    uint8_t armorTaken;
    uint8_t any = 0;
    uint8_t refresh = 0;
    SfAddress armorMsg = 0;
    SfAddress weaponMsg = 0;
    int32_t i;

    if (mScriptedCamInUse != 0 || *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0) {
        return 0;
    }
    if (id != *(int16_t *)(gPlayerInfo + 2)) {
        if (gMultiPlayerFlag) {
            data = (SfPickupData *)(gOtherPlayerInfo + 1084);
            if (id == *(int16_t *)(gPlayer2Gobj[0] + 2))
                data = (SfPickupData *)(gOtherPlayerInfo + 2856 + 1084);
        } else {
            data = (SfPickupData *)(gOtherPlayerInfo + 1084);
        }
    } else {
        data = (SfPickupData *)((uint8_t *)&gPlayerInfo + 1084);
    }
    for (i = data->count - 1; i >= 0; i--) {
        int16_t ref;
        uint8_t took;
        uint8_t consumed;
        int32_t weapon;
        int32_t match;

        if (!manual ? data->manualOnly[i] != 0
                    : ((ref = data->ref[i]) != -1 && (*(uint8_t *)gGobjArray[ref] & 0x20)))
            continue;
        took = 0;
        consumed = 0;
        armorTaken = 0;
        if (!manual)
            consumed = data->manualOnly[i] == 0;
        weapon = data->weapon[i];
        match = iPickupHandleMatchedWeaponID(id, weapon);
        if (match != 0) {
            if (PT_BIT(*(uint8_t **)(gobj + 32) + 60, match)) {
                if (!WeaponHasMaxAmmo(gobj, match)) {
                    int32_t added;
                    added = WeaponAddAmmo(gobj, match, data->amount[i]);
                    took = 1;
                    StringTakeObjectMsg(id, &weaponMsg, added, gWeaponPickupAmmo[weapon].message_10, 2);
                } else {
                    StringTakeObjectMsg(id, &weaponMsg,
                                        gWeaponPickupAmmo[weapon].ammo_00 * ((gWeaponPickupAmmo[weapon].clips_03 & 7) + 1),
                                        gWeaponPickupAmmo[weapon].message_10, 3);
                }
            } else {
                int32_t other;
                if (gWeaponPickupAmmo[match].ammo_00)
                    other = gWeaponPickupAmmo[match].ammoType_04;
                else
                    other = 0;
                if (gWeaponPickupAmmo[match].transfer_04) {
                    if (other && PT_BIT(*(uint8_t **)(gobj + 32) + 60, other))
                        WeaponTransferAmmo(gobj, other, match);
                }
                took = 1;
                WeaponAdd(gobj, match, data->amount[i]);
                {
                    /* FORCED: single-use temporary; only moves the message load ahead of the amount load (retail lbu a3 before lh a2). */
                    int32_t type = gWeaponPickupAmmo[weapon].message_10;
                    StringTakeObjectMsg(id, &weaponMsg, data->amount[i], type, 1);
                }
            }
            iPickupObjectTakenMsg(id, weaponMsg, weapon);
        }
        if (data->kind[i]) switch (data->kind[i]) {
        case 1:
            if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 6) < 600) {
                armorTaken = 1;
                StringTakeObjectMsg(id, &armorMsg, 1, 36, 1);
                if (consumed) {
                    int16_t *armor = (int16_t *)(*(uint8_t **)(gobj + 24) + 6);
                    int32_t value = *armor + 250;
                    /* FORCED: constant held in a local so the clamp compares with a register (retail li 600; slt) instead of slti 601. */
                    int32_t limit;
                    limit = 600;
                    if (value > limit)
                        value = 600;
                    *armor = value;
                } else {
                    *(int16_t *)(*(uint8_t **)(gobj + 24) + 6) = 600;
                }
            } else {
                StringTakeObjectMsg(id, &armorMsg, 1, 36, 3);
            }
            iPickupObjectTakenMsg(id, armorMsg, 40);
            break;
        }
        if (took || armorTaken) {
            if (manual && data->ref[i] != -1) {
                ref = data->ref[i];
                PickupItemFromCrateComplete(id, ref, gameObjectsInfo[ref * 76 + 42]);
            }
            any = 1;
            if (consumed)
                refresh = 1;
        }
        if (consumed)
            iPickupUpdateData((uint8_t *)data, i);
    }
    if (refresh) {
        SysExeTickQueueTimer(iPickupEquipSound, 1, gobj);
        if (gMultiPlayerFlag)
            SF3FOG_Arena1PlayPlayerCue(gobj, 8);
    }
    return any;
}