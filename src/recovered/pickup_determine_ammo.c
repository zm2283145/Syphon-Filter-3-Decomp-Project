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
