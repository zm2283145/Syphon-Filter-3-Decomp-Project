#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_get_player_fire_rate.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int WeaponGetPlayerFireRate(int weapon)
{
    extern struct { unsigned int word[9]; } gWeaponInfo[];
    return (gWeaponInfo[weapon == 2 ? 1 : weapon].word[6] >> 26) & 0x1f;
}
