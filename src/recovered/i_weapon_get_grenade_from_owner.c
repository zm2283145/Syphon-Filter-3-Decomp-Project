#include <stdint.h>
/* Adapted from SF2 src/recovered/sf2_i_weapon_get_grenade_from_owner.c: SF3 player records are 0x594 bytes and the field is at +0xf4. Names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int iWeaponGetGrenadeFromOwner(char *owner)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern int npcFindGrenade(char *);
    if (owner == gPlayerInfo[0].gobj || owner == gPlayerInfo[1].gobj)
        return *(int *)(*(char **)(owner + 0x20) + 0x18);
    return npcFindGrenade(owner);
}
