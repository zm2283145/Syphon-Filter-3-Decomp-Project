#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_set_previous_next_ids.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void WeaponSetPreviousNextIDs(int id, int prev, int next)
{
    extern char mWeaponPrev[];
    extern char mWeaponNext[];
    mWeaponPrev[id] = prev;
    mWeaponNext[id] = next;
}
