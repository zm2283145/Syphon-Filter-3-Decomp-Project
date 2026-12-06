/* SF3 MAIN 0x80041DA0: ported from SF2 src/recovered/sf2_sweep_round13.c (sf_func_80040CBC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 layout: the gobj sub-object weapon fields are at +0xE4/+0xEC/+0xF0 (SF2 +0xCC/+0xD4/+0xD8). SF2's header-only SfWeaponPickupView view and iSaveBitArrayTest inline are restated in the source (SF3's include tree lacks them). */
#include "sf2/recovered.h"

/* Weapon pickup table view (same layout as SF2 SfWeaponPickupView). */
typedef struct SfWeaponPickupView {
    uint8_t ammo_00;
    uint8_t pad_01[2];
    uint8_t clips_03;
    uint8_t pad_04[12];
    uint8_t message_10;
    uint8_t pad_11[19];
} SfWeaponPickupView;

/* Save-bit test helper (same body as SF2 include/sf/recovered.h iSaveBitArrayTest). */
static inline int32_t iSaveBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

/* PlayerReinit: Level-start player loadout: copies two level values into the player record, picks the Gabe or Lian loadout row (always row 1 in multiplayer), adds up to five weapons with their ammo scaled by the weapon table, then selects the first weapon, sets its CAS type and refreshes the HUD; saves the preserved player state in single player. */
void PlayerReinit(uint8_t *gobj) {
    extern uint8_t *gLevData2;
    extern uint32_t gLevelIsGabe[];
    extern int16_t gSysInfo[];
    extern SfWeaponPickupView gWeaponPickupAmmo[];
    extern void WeaponAdd(uint8_t *gobj, int32_t weapon, int32_t ammo);
    extern void PlayerCASInit(uint8_t *gobj, int32_t type);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t flag);
    extern void WeaponReplace(uint8_t *gobj);
    extern void InterfaceWeaponChange(int32_t weapon);
    extern void SavePlayerPreserve(void);
    int32_t gabe;
    int32_t i;
    int32_t idx;
    int32_t weapon;
    int32_t count;
    uint8_t *slot;
    uint8_t *info;

    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[4] = ((uint16_t *)gLevData2)[23];
    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[3] = ((uint16_t *)gLevData2)[24];
    if (gMultiPlayerFlag != 0) {
        gabe = 1;
    } else {
        gabe = iSaveBitArrayTest(gLevelIsGabe, gSysInfo[0]);
    }
    for (i = 0; (gLevData2 + (idx = i + gabe * 10))[0x15] != 0 && i < 10; i += 2) {
        int32_t w;
        int32_t ammo;
        int32_t total;
        slot = gLevData2 + (i + gabe * 10);
        w = slot[0x15];
        ammo = gWeaponPickupAmmo[w].ammo_00;
        count = slot[0x16];
        if (ammo != 0) {
            if (gWeaponPickupAmmo[w].clips_03 & 7) {
                total = ammo * count;
            } else {
                total = gWeaponPickupAmmo[w].pad_01[1] * count;
            }
        } else {
            total = count;
        }
        WeaponAdd(gobj, w, total);
    }
    { uint8_t *p = gLevData2 + gabe * 10; weapon = p[0x15]; }
    *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4) = weapon;
    info = *(uint8_t **)(gobj + 0x20);
    *(int32_t *)(info + 0xEC) = *(int32_t *)(info + 0xE4);
    PlayerCASInit(gobj, (*(uint32_t *)&gWeaponPickupAmmo[weapon] >> 27) & 7);
    WeaponSelect(gobj, weapon, 1);
    WeaponReplace(gobj);
    InterfaceWeaponChange(*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xF0));
    if (gMultiPlayerFlag == 0) {
        SavePlayerPreserve();
    }
}
