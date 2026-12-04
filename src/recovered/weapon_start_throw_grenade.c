#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_start_throw_grenade.c; names from the SF2 SYPHON.MAP. */

void WeaponStartThrowGrenade(int owner)
{
    extern unsigned char *iWeaponGetGrenadeFromOwner(int);
    unsigned char *grenade = iWeaponGetGrenadeFromOwner(owner);
    if (grenade) {
        grenade[0] = 0;
        grenade[1] = 255;
    }
}
