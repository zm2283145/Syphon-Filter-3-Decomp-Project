/* WeaponReload: name by position from the SF2 prototype SYPHON.MAP (same 164-byte size). Tops up the weapon's loaded
 * count from its reserve up to the clip size (gWeaponSpriteInfo[weapon].clipSize, name guessed) and refreshes the
 * weapon display; returns 1 when anything was reloaded. Field names are guesses. */
#include <stdint.h>
typedef struct { uint16_t reserve; uint16_t loaded; } AmmoPair;
typedef struct { uint16_t count; uint16_t id; uint8_t clipSize; uint8_t pad[31]; } WeaponSpriteInfo; /* 36 bytes */
extern WeaponSpriteInfo gWeaponSpriteInfo[];
extern void InterfaceWeaponDisplayUpdate(void *iface);

int WeaponReload(uint8_t *gobj, int weapon)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    AmmoPair *ammo = (AmmoPair *)(info + (weapon * 4 + 68));
    int need;
    int reserve = ammo->reserve;

    if (reserve != 0) {
        need = gWeaponSpriteInfo[weapon].clipSize - ammo->loaded;
        if (need > 0) {
            if (need < reserve) {
                ammo->reserve -= need;
                ammo->loaded += need;
            } else {
                ammo->loaded += reserve;
                ammo->reserve = 0;
            }
            InterfaceWeaponDisplayUpdate(*(void **)(info + 240));
            return 1;
        }
    }
    return 0;
}

