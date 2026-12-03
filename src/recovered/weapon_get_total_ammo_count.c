#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_get_total_ammo_count.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int WeaponGetTotalAmmoCount(int a, int b)
{
    extern void WeaponGetRounds(int, int, int *, int *);
    int clip, reserve;
    WeaponGetRounds(a, b, &clip, &reserve);
    return clip + reserve;
}
