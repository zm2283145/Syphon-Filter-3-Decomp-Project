#include "sf3/script.h"

/* 36-byte weapon records; the SF2 prototype counterpart reads the same
 * per-pickup byte from gWeaponInfo. The table name here is a guess. */
typedef struct SfWeaponAmmoView36 {
    uint8_t pickup_ammo_00;
    uint8_t pickup_ammo_alt_01;
    uint8_t pad_02[34];
} SfWeaponAmmoView36;

extern SfWeaponAmmoView36 gWeaponPickupAmmo[];

void WeaponAdd();
void ssGabeAddAmmo(weapon, clips) uint16_t weapon; int32_t clips;
{
    int32_t rounds;
    if (gWeaponPickupAmmo[(uint16_t)weapon].pickup_ammo_00) {
        rounds = clips * gWeaponPickupAmmo[(uint16_t)weapon].pickup_ammo_00;
    } else {
        rounds = clips * gWeaponPickupAmmo[(uint16_t)weapon].pickup_ammo_alt_01;
    }
    WeaponAdd(gPlayerInfo, weapon, rounds);
}
