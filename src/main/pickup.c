/* SF3 unit: pickup_data_ids | PickupSetDataIDs */
#include "sf3/recovered.h"

void PickupSetDataIDs(uint32_t packed, uint16_t *bit6, uint16_t *data_id)
{
    uint32_t id = packed & 0x3f;
    uint32_t bit = (packed >> 6) & 1;
    *data_id = id;
    *bit6 = bit;
}

/* SF3 unit: pickup_determine_ammo | iPickupObjectDetermineAmmo */
#include "sf3/recovered.h"

/* iPickupObjectDetermineAmmo: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800AB59C); symbols relocated to SF3 addresses. */

int32_t iPickupObjectDetermineAmmo(uint8_t *object, int32_t unused, int32_t type, int32_t ammo, int32_t weapon)
{
    typedef struct SfWeaponInfo36 {
        uint8_t pad_00[12];
        uint8_t clip_0c;
        uint8_t ammo_0d;
        uint8_t ammo_0e;
        uint8_t flags_0f;
        uint8_t pad_10[20];
    } SfWeaponInfo36;
    extern SfWeaponInfo36 gWeaponInfo[];
    extern uint8_t gMultiPlayerFlag;
    int32_t n, max;

    if (type == 72 || gWeaponInfo[weapon].clip_0c == 0)
        n = gWeaponInfo[weapon].ammo_0d;
    else if (!gMultiPlayerFlag || !(gWeaponInfo[weapon].flags_0f & 7))
        n = gWeaponInfo[weapon].ammo_0e;
    else
        n = gWeaponInfo[weapon].clip_0c;
    if (ammo == 0) {
        if (n > 0) {
            ammo = n;
            if (type == 72)
                ammo *= (gWeaponInfo[weapon].flags_0f & 7) + 1;
        } else {
            ammo = gWeaponInfo[weapon].clip_0c != 0;
        }
    } else {
        if (n > 0) {
            int32_t t = n * ammo;
            ammo = t;
        }
        max = gWeaponInfo[weapon].clip_0c * ((gWeaponInfo[weapon].flags_0f & 7) + 1);
        if (gWeaponInfo[weapon].clip_0c && max < ammo)
            ammo = max;
    }
    return ammo;
}

/* SF3 unit: pickup_object_add_use_strings | PickupObjectAddUseStrings */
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

/* SF3 unit: pickup_object_set | PickupObjectSet */
#include "sf3/recovered.h"

/* PickupObjectSet: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800AB7E8); symbols relocated to SF3 addresses. */

void PickupObjectSet(int32_t object, int16_t id, int32_t value_36, int32_t value_2c, int32_t value_18, uint8_t value_40)
{
    typedef struct SfPickupList {
        int32_t count;
        int16_t id_04[10];
        int16_t value_18[10];
        uint8_t value_2c[10];
        uint8_t value_36[10];
        uint8_t value_40[10];
    } SfPickupList;
    extern int32_t mScriptedCamInUse;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
    extern SfPickupList gPlayer1Pickups[] __asm__("gPlayerInfo+0x43C");
    extern SfPickupList gSharedPickups[];
    SfPickupList *list;
    int32_t n;

    if (mScriptedCamInUse == 0 && *(int16_t *)(*(uint8_t **)(((uint8_t **)gGobjArray)[object] + 24) + 8) > 0) {
        if (object != *(int16_t *)(gPlayerInfo + 2)) {
            if (gMultiPlayerFlag) {
                list = gSharedPickups;
                if (object == *(int16_t *)(gPlayer2Gobj[0] + 2))
                    list = (SfPickupList *)((uint8_t *)gSharedPickups + 2856);
            } else {
                list = gSharedPickups;
            }
        } else {
            list = gPlayer1Pickups;
        }
        n = list->count;
        if (n < 10) {
            list->id_04[n] = id;
            list->value_36[n] = value_36;
            list->value_2c[n] = value_2c;
            list->value_18[n] = value_18;
            list->value_40[n] = value_40;
            list->count++;
        }
    }
}

/* SF3 unit: pickup_complete_notify | sf_pickup_complete_notify */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800AB8E8); names from the SF2 SYPHON.MAP. */

/* Notify the objective and interaction handlers after pickup. */
void iPickupObjectivesCode(uint8_t *gobj, int32_t arg)
{
    extern void (*gObjectInteractionCallback)(int32_t);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    if (gObjectInteractionCallback != 0)
        gObjectInteractionCallback(*(int16_t *)(gobj + 2));
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    LevelCheckObjectives(gobj, arg, 0);
}

/* SF3 unit: i_pickup_complete | iPickupComplete */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800AB96C); names from the SF2 SYPHON.MAP. */

/* Adapted from the SF2 repository source (src/recovered/pickup_complete.c); name from the SF2 SYPHON.MAP.
 * SF3 drops SF2's gSysInfo == 20 check: the re-activation timer is queued in multiplayer only. */
void iPickupComplete(uint8_t *gobj, int32_t arg)
{
    extern uint8_t gMultiPlayerFlag_far[];
    extern void UseObjReactivate();
    extern void SysExeTickQueueTimer(SfAddress, int32_t, uint8_t *);
    extern void iPickupObjectivesCode(uint8_t *, int32_t);
    uint16_t bit6, data_id;
    gobj[0] |= 0x20;
    iPickupObjectivesCode(gobj, arg);
    PickupSetDataIDs(gobj[1], &bit6, &data_id);
    if (gMultiPlayerFlag_far[0] != 0)
        SysExeTickQueueTimer((SfAddress)UseObjReactivate, 600, gobj);
}
/* SF3 unit: i_pickup_equip_sound | iPickupEquipSound */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_equip_sound.c, SF2 retail 0x800AB9F0); names from the SF2 SYPHON.MAP. */

void iPickupEquipSound(uint32_t sound)
{
    extern void SysPlaySong(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    SysPlaySong(1, 0x18, sound, 0);
}

/* SF3 unit: pickup_object_crate_opened | iPickupFromCrate */
#include "sf3/recovered.h"

/* iPickupFromCrate: SYPHON.MAP name by position (SF2 prototype 0x800A9CB8, same 248-byte size, directly before PickupObjectOpenCrate; identified by SF2 main-b round 9): plays the object's song and, for a model with a detail definition whose anim has flag 8, removes the damage decals and shows the detail definition. */

/* GUESSED name: SF3-only pickup helper between iPickupEquipSound and PickupObjectOpenCrate (no SYPHON.MAP counterpart).
 * gameObjectsInfo_far / gameObjectsModelInfo_far / ObjectPlaySong / EGSDisplayRemoveDamage / EGSAnimShowDetailDef are
 * the names used by the other SF3 sources. */
typedef struct SfPickupObjectInfo {
    int32_t model_00;
    uint8_t pad_04[38];
    uint8_t song_2a;
    uint8_t pad_2b[31];
    int16_t sound_4a;
    uint8_t pad_4c[0];
} SfPickupObjectInfo;

typedef struct SfPickupModelInfo {
    int32_t data_00;
    uint8_t *detail_04;
    uint8_t pad_08[12];
} SfPickupModelInfo;

extern SfPickupObjectInfo *gameObjectsInfo_far;
extern SfPickupModelInfo *gameObjectsModelInfo_far;
extern void ObjectPlaySong(int32_t song, int32_t sound, int32_t a, int32_t b, int32_t c, uint8_t *gobj, int32_t d);
extern void EGSDisplayRemoveDamage(uint8_t *gobj);
extern void EGSAnimShowDetailDef(uint8_t *anim);

void iPickupFromCrate(uint8_t *gobj)
{
    ObjectPlaySong(gameObjectsInfo_far[*(int16_t *)(gobj + 2)].song_2a, gameObjectsInfo_far[*(int16_t *)(gobj + 2)].sound_4a, 0, 0, 0, gobj, 0);
    if (*gameObjectsModelInfo_far[gameObjectsInfo_far[*(int16_t *)(gobj + 2)].model_00].detail_04 != 0
        && ((*(uint8_t **)(gobj + 8))[10] & 8)) {
        EGSDisplayRemoveDamage(gobj);
        EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
}
/* SF3 unit: pickup_object_open_crate | PickupObjectOpenCrate */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_equip_sound.c, SF2 retail 0x800ABB14); names from the SF2 SYPHON.MAP. */

void PickupObjectOpenCrate(uint32_t unused, int32_t index)
{
    extern void iPickupFromCrate(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint8_t *argument);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    if (!(object[0] & 0x20)) {
        SysExeTickQueueTimer(iPickupFromCrate, 16, object);
    }
}

/* SF3 unit: pickup_item_from_crate_complete | PickupItemFromCrateComplete */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_complete.c, SF2 retail 0x800ABB68); names from the SF2 SYPHON.MAP. */

void PickupItemFromCrateComplete(int32_t id, int32_t index, int32_t arg)
{
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iPickupEquipSound(uint8_t *);
    extern void iPickupComplete(uint8_t *, int32_t);
    extern void UseObject(int32_t, uint8_t *);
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
        UseObject(id, gobj);
    }
}

/* SF3 unit: pickup_object_taken_msg | iPickupObjectTakenMsg */
#include "sf3/recovered.h"

/* iPickupObjectTakenMsg: SYPHON.MAP name (SF2 counterpart, same TextIsStringShowing/TextComputeChecksum/strlen/TextChangeStringDuration/TextRemoveString/InterfaceMessage sequence). Picks player 1, player 2 (multiplayer) or the shared record like PickupObjectSet; list of 41 message handles at record+1160 with checksums at +164. Index-first address (slot << 2) + list keeps retail's addu operand order. */

typedef struct SfTakenMsgList {
    int32_t string_00[41];
    uint8_t checksum_a4[41];
} SfTakenMsgList;

extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
extern uint8_t gOtherPlayerInfo[] __asm__("gPlayerCameraArray+0x3538");
extern int32_t TextIsStringShowing(int32_t string);
extern void TextChangeStringDuration(int32_t string, int32_t duration);
extern void TextRemoveString(int32_t string);
extern int32_t InterfaceMessage(int32_t a, const uint8_t *msg, int32_t b);
extern int32_t strlen(const uint8_t *s);

void iPickupObjectTakenMsg(int32_t id, const uint8_t *msg, int32_t slot)
{
    uint8_t *info;
    SfTakenMsgList *list;
    int32_t *entry;
    uint8_t show;

    if (id != *(int16_t *)(gPlayerInfo + 2)) {
        if (gMultiPlayerFlag) {
            info = gOtherPlayerInfo;
            if (id == *(int16_t *)(gPlayer2Gobj[0] + 2))
                info = gOtherPlayerInfo + 2856;
        } else {
            info = gOtherPlayerInfo;
        }
    } else {
        info = (uint8_t *)&gPlayerInfo;
    }
    list = (SfTakenMsgList *)(info + 1160);
    entry = (int32_t *)((uint32_t)(slot << 2) + (uint32_t)list);
    if (TextIsStringShowing(*entry)) {
        if (list->checksum_a4[slot] == (uint8_t)TextComputeChecksum(msg)) {
            TextChangeStringDuration(*entry, strlen(msg) * 2 + 24);
            show = 0;
        } else {
            TextRemoveString(*entry);
            show = 1;
        }
    } else {
        show = 1;
    }
    if (show) {
        list->string_00[slot] = InterfaceMessage(*(int32_t *)(info + 240), msg, 0);
        list->checksum_a4[slot] = TextComputeChecksum(msg);
    }
}
/* SF3 unit: pickup_handle_matched_weapon_id | iPickupHandleMatchedWeaponID */
#include "sf3/recovered.h"

/* The SF2 prototype places iPickupHandleMatchedWeaponID before PickupObjectIsNotMaxed.
 * Return the associated weapon when the player already owns it. */
#ifdef SF_PS1_MATCHING
#define PICKUP_REGISTER(name) __asm__(name)
#else
#define PICKUP_REGISTER(name)
#endif

typedef struct SfWeaponMatchView {
    uint8_t pad_00[12];
    uint8_t pickupAmmo_0c;
    uint8_t pad_0d[3];
    uint32_t flags_10;
    uint8_t pad_14[16];
} SfWeaponMatchView;

extern SfWeaponMatchView gWeaponInfo[];

int32_t iPickupHandleMatchedWeaponID(int32_t id, int32_t weapon)
{
    register int32_t original PICKUP_REGISTER("$7") = weapon;
    register int32_t ammo PICKUP_REGISTER("$5");

    if (gWeaponInfo[original].pickupAmmo_0c != 0) {
        register uint32_t flags PICKUP_REGISTER("$2") = gWeaponInfo[original].flags_10;
        ammo = flags >> 8;
#ifdef SF_PS1_MATCHING
        /* Keep the original ID and both stages of the six-bit lookup live together. */
        __asm__("" : : "r"(ammo), "r"(flags), "r"(original));
#endif
        ammo &= 0x3F;
    } else {
        ammo = 0;
    }

    if (!((gWeaponInfo[original].flags_10 >> 6) & 1) && ammo != 0) {
        uint32_t *bits = (uint32_t *)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[id] + 32) + 60);
        int32_t index = ammo;
        uint32_t tag = (uintptr_t)bits & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index = ammo + (tag << 3);
            bits = (uint32_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = index >> 5;
        mask = 1u << (index & 0x1F);
        if (bits[word] & mask)
            return ammo;
    }
    return original;
}

/* SF3 unit: pickup_object_is_not_maxed | PickupObjectIsNotMaxed */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* PickupObjectIsNotMaxed: SYPHON.MAP name (SF2 counterpart between iPickupHandleMatchedWeaponID and iPickupUpdateData; same calls PickupSetDataIDs, iPickupHandleMatchedWeaponID, WeaponHasMaxAmmo, StringTakeObjectMsg, iPickupObjectTakenMsg). SF3 drops SF2's SysPostMessage, takes the 600-unit armour check message type 36 and finishes with iPickupObjectivesCode. result is set after the first StringTakeObjectMsg call to keep retail's scheduling. */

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
extern void iPickupObjectivesCode(uint8_t *, int32_t);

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
        iPickupObjectivesCode(pickup, gameObjectsInfo[*(int16_t *)(pickup + 2) * 76 + 42]);
    }
    return result;
}

/* SF3 unit: pickup_update_data | iPickupUpdateData */
#include "sf3/recovered.h"

void iPickupUpdateData(uint8_t *data, int32_t index)
{
    register int32_t previous __asm__("$2") = *(const int32_t *)data;
    int32_t count;
    *(uint32_t *)data = (uint32_t)previous - 1u;
    /* Retain the old count separately from its updated storage. */
    __asm__("" : "=r"(previous) : "0"(previous));
    count = previous;
    if (index < count) {
        uint32_t next = (uint32_t)index + 1u;
        do {
            uint8_t *destination = data + index;
            const uint8_t *source = data + next;
            ((int16_t *)(data + 4))[index] = ((const int16_t *)(data + 4))[next];
            destination[0x36] = source[0x36];
            destination[0x2c] = source[0x2c];
            ((int16_t *)(data + 0x18))[index] =
                ((const int16_t *)(data + 0x18))[next];
            destination[0x40] = source[0x40];
            ++index;
            ++next;
        } while (index < count);
    }
    ((int16_t *)(data + 4))[count] = -1;
    (data + count)[0x36] = 0;
    (data + count)[0x2c] = 0;
    *(uint16_t *)(data + 0x18 + (uint32_t)count * 2) = 0;
    (data + count)[0x40] = 0;
}

/* SF3 unit: pickup_object_take | PickupObjectTake */
#include "sf3/mission_names.h"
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
extern void MultiPlayerTrashTalk(uint8_t *gobj, int32_t cue);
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
            MultiPlayerTrashTalk(gobj, 8);
    }
    return any;
}
/* SF3 unit: use_set_lev_spec_obj_callback | UseSetLevSpecObjCallback */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/level_object_callback.c, SF2 retail 0x800AC6A4); names from the SF2 SYPHON.MAP. */

extern uint32_t sf_use_object_interaction_callback_word;

uint32_t UseSetLevSpecObjCallback(uint32_t callback_word)
{
    uint32_t previous = sf_use_object_interaction_callback_word;
    sf_use_object_interaction_callback_word = callback_word;
    return previous;
}

/* SF3 unit: wide_door | IsWideDoor */
#include "sf3/recovered.h"

uint32_t IsWideDoor(const uint8_t *gobj)
{
    SfAddress model = *(const SfAddress *)(gobj + 8);
    int32_t width;
    int32_t depth;
    uint32_t wide;
    gobj = (const uint8_t *)(uintptr_t)
           *(const SfAddress *)(uintptr_t)(model + 0x10);
    width = *(const int32_t *)(gobj + 0x10) - *(const int32_t *)gobj;
    wide = 0;
    if (width >= 225) {
        wide = 1;
    } else {
        depth = *(const int32_t *)(gobj + 0x18) -
                *(const int32_t *)(gobj + 8);
        if (depth >= 225)
            wide = 1;
    }
    return wide;
}

/* SF3 unit: elevator_door_set_info | ElevatorDoorSetInfo */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/elevator_door_info.c, SF2 retail 0x800AC708); names from the SF2 SYPHON.MAP. */

void ElevatorDoorSetInfo(int32_t id, int32_t door, int32_t elevator)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_elevator_door_info_npc[];
    extern void ObjectRefMultiSYSPOSTMSG4Ex(int16_t, int16_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    int16_t *info;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            info = (int16_t *)sf_elevator_door_info_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                info = (int16_t *)(sf_elevator_door_info_npc + 0xB28);
        } else
            info = (int16_t *)sf_elevator_door_info_npc;
    } else
        info = (int16_t *)((uint8_t *)gPlayerInfo + 0x560);
    info[0] = door;
    info[1] = elevator;
    if (elevator != -1)
        ObjectRefMultiSYSPOSTMSG4Ex(elevator, id, 18, 3, 0, 0, 0, 0);
}

/* SF3 unit: elevator_door_stop_check | ElevatorDoorStopCheck */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/elevator_door_info.c, SF2 retail 0x800AC7C4); names from the SF2 SYPHON.MAP. */

void ElevatorDoorStopCheck(int32_t id, int32_t door)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_elevator_door_info_npc[];
    extern void ElevatorDoorSetInfo(int32_t, int32_t, int32_t);
    int16_t *info;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            info = (int16_t *)sf_elevator_door_info_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                info = (int16_t *)(sf_elevator_door_info_npc + 0xB28);
        } else
            info = (int16_t *)sf_elevator_door_info_npc;
    } else
        info = (int16_t *)((uint8_t *)gPlayerInfo + 0x560);
    if (info[0] == door) {
        SysPostMessage(0x16, 3, id, info[1], 0, 0, 0, 0);
        ElevatorDoorSetInfo(id, -1, -1);
    }
}

/* SF3 unit: i_pickup_automatic_action_msg_handler | iPickupAutomaticActionMsgHandler */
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

/* SF3 unit: pickup_obj_dispatch | PICKUPObjDispatch */
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t;

typedef struct { int32_t snd; uint8_t pad4[0x26]; uint8_t kind; uint8_t pad2B[5]; int32_t next; uint8_t pad34[0x16]; int16_t sub; } XEnt;
typedef struct { uint8_t pad0[4]; uint8_t *on; uint8_t pad8[0xC]; } Snd;
typedef struct { uint8_t pad0[8]; uint8_t b8; uint8_t pad9; uint8_t bA; } Sub8;
typedef struct { uint8_t pad0[0x108]; int16_t x, y, z; } Body;
typedef struct { union { int32_t w; struct { uint8_t fl; uint8_t b1; int16_t type; } s; } u; uint8_t pad4[4]; Sub8 *p8; Body *pC; } Obj;
typedef struct { uint16_t msg; uint16_t pad2; int32_t a4; int32_t idx; union { int32_t id; int32_t *p; } arg; } Msg;
typedef struct { int32_t vx, vy, vz; } V3;

extern XEnt *D_80121BFC;
extern Obj **D_80121C00;
extern Snd *D_801222EC;

void func_800AF3E8(int32_t a, Obj *o, int32_t k, int32_t s);
void func_80099D14(Obj *o, int32_t a, int32_t b, int32_t c);
void func_80099DC4(Obj *o, int32_t a, int32_t b, int32_t c, int32_t d);
void func_80099E34(Obj *o);
void func_80099E14(Obj *o);
void func_80044FA4(int32_t t, V3 *v);
uint8_t func_800AD104(int32_t id, int32_t t);
void func_8002B608(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void func_800AE268(int32_t id, Obj *o, int32_t s, int32_t b);
void func_800AD698(int32_t id, Obj *o, int32_t n);
void func_80046EE8(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void func_800AD7E8(int32_t id, int32_t t);
uint8_t PickupObjectTake(int32_t id, uint8_t manual);
void PickupItemFromCrateComplete(int32_t id, int32_t index, int32_t arg);
void func_80018384(Sub8 *p);
void func_8016733C(uint8_t *o, int32_t k, int32_t s);

void PICKUPObjDispatch(Msg *m)
{
    Obj *obj;
    int32_t kind;
    int32_t sub;
    uint8_t fl;
    int32_t id;
    int32_t snd;
    int32_t i;
    V3 v;
    V3 pos;
    Body *b;
    Sub8 *p;
    int32_t msg;

    obj = D_80121C00[m->idx];
    kind = D_80121BFC[obj->u.s.type].kind;
    sub = D_80121BFC[obj->u.s.type].sub;
    msg = m->msg;
    if (msg == 9) {
        if ((obj->u.w & 0x24) == 4)
            func_800AF3E8(m->a4, obj, kind, sub);
    } else if (msg == 5) {
        if (*D_801222EC[D_80121BFC[m->idx].snd].on != 0 && kind != 0x47) {
            func_80099D14(obj, 1, 0, 0);
            func_80099DC4(obj, 1, 0, 1, 0);
        }
    } else if (msg == 4) {
        if (*D_801222EC[D_80121BFC[m->idx].snd].on != 0 && kind != 0x47) {
            func_80099E34(obj);
            func_80099E14(obj);
        }
    } else if (msg == 16) {
        fl = obj->u.s.fl;
        if (!(fl & 4)) {
            id = m->arg.id;
            if (!(fl & 0x20)) {
                if (kind != 0x47) {
                    func_80044FA4(obj->u.s.type, &v);
                    b = D_80121C00[id]->pC;
                    pos.vx = b->x;
                    pos.vy = b->y;
                    pos.vz = b->z;
                    snd = 0x15;
                    if (v.vy < pos.vy + 0x40)
                        snd = 0x14;
                    if (!func_800AD104(id, obj->u.s.type)) {
                        obj->u.s.fl |= 4;
                        func_8002B608(snd, 4, obj->u.s.type, id, 0, 0, 0, 0);
                        if (kind != 0x49) {
                            func_800AE268(id, obj, sub, obj->u.s.b1);
                        } else {
                            func_800AD698(id, obj, 0x28);
                            func_80046EE8(obj->u.s.type, obj->u.s.type, 0x10, 5, id, 0, 0, 0);
                        }
                    }
                } else {
                    obj->u.s.fl = fl | 4;
                    func_800AF3E8(id, obj, kind, sub);
                }
            }
        }
    } else if (msg == 17) {
        fl = obj->u.s.fl;
        if (fl & 4) {
            id = m->arg.id;
            if (kind == 0x47) {
                obj->u.s.fl = fl & 0xFB;
            } else if (func_800AD104(id, obj->u.s.type)) {
                obj->u.s.fl &= 0xFB;
                func_800AD7E8(id, obj->u.s.type);
                func_8002B608(0x17, 4, obj->u.s.type, id, 0, 0, 0, 0);
                if (kind == 0x49)
                    func_80046EE8(obj->u.s.type, obj->u.s.type, 0x11, 5, id, 0, 0, 0);
            }
        }
    } else if (msg == 20 || msg == 21) {
        PickupObjectTake(m->a4, 1);
        if (kind == 0x49) {
            i = obj->u.s.type;
            PickupItemFromCrateComplete(m->a4, i, kind);
            while ((i = D_80121BFC[i].next) != -1) {
                if (!(D_80121C00[i]->u.s.fl & 0x20))
                    PickupItemFromCrateComplete(m->a4, i, D_80121BFC[i].kind);
            }
        }
        fl = obj->u.s.fl;
        if (fl & 0x20)
            obj->u.s.fl = fl & 0xFB;
    } else if (msg == 39) {
        *m->arg.p = obj->u.s.fl;
    } else if (msg == 40) {
        obj->u.s.fl = *m->arg.p;
        if ((obj->u.s.fl & 0x20) && *D_801222EC[D_80121BFC[m->idx].snd].on != 0) {
            p = obj->p8;
            if (p->bA & 8) {
                if (kind != 0x47)
                    func_80018384(p);
                else
                    p->b8 |= 8;
            }
        }
    } else if (msg == 2) {
        func_8016733C((uint8_t *)obj, kind, sub);
    }
}

