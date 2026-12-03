/* WeaponTransferAmmo: name by position from the SF2 prototype SYPHON.MAP (same 144-byte size). Moves a weapon's
 * clip + spare ammo to another weapon, reselects if it was current, then removes it. Record layout is a guess:
 * ammo pairs at +68 (4 bytes per weapon), current weapon id at +228. */
#include <stdint.h>
typedef struct { uint16_t clip, spare; } AmmoPair;
typedef struct { uint8_t pad[228]; int32_t current; } WeaponInfo;
extern void WeaponAdd(void *gobj, int weapon, int ammo);
extern void WeaponSelect(void *gobj, int weapon, int flag);
extern void WeaponRemove(void *gobj, int weapon);

void WeaponTransferAmmo(uint8_t *gobj, int from, int to)
{
    WeaponInfo *info = *(WeaponInfo **)(gobj + 32);
    AmmoPair *a = (AmmoPair *)info + from;

    a += 17;
    WeaponAdd(gobj, to, a->clip + a->spare);
    if (info->current == from)
        WeaponSelect(gobj, to, 0);
    WeaponRemove(gobj, from);
}
