/* Localized PAL version of src/recovered/i_rotate_weapon_menu.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* iRotateWeaponMenu: name from the SF2 prototype SYPHON.MAP; iMakeWeaponMenuSprites (0x8005E63C) named by position. */
#include <stdint.h>
typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite; /* 12 bytes */
typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
extern void iDestroyWeaponMenuSprites(uint8_t *iface);
extern void iMakeWeaponMenuSprites(uint8_t *iface);
extern void SpriteSetMultiXY(MenuSprite *sprite, int x, int y);

void iRotateWeaponMenu(uint8_t *iface, int rot)
{
    WeaponMenu *menu = (WeaponMenu *)(iface + (2604 + PAL_HUD_SHIFT));
    int i;

    iDestroyWeaponMenuSprites(iface);
    iMakeWeaponMenuSprites(iface);
    for (i = 0; i < 7; i++) {
        int slot = i - 3;
        SpriteSetMultiXY(&menu->items[i], (slot + rot) * 96, *(int32_t *)(iface + 16) + 20);
    }
}
