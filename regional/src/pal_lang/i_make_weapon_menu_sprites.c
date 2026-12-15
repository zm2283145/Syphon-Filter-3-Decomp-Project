/* Localized PAL version of src/recovered/i_make_weapon_menu_sprites.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* iMakeWeaponMenuSprites: name from the SF2 prototype SYPHON.MAP; gWeaponSpriteInfo (0x80132B78, 36-byte records)
 * and the sprite/menu layouts are GUESSES. The sprite count passed to SpriteCreateMulti is the clear-loop index,
 * as in retail (it equals the count when the loop ends). */
#include <stdint.h>
typedef struct { uint8_t pad0[36]; int32_t a; int32_t b; } SpriteTemp; /* 44 bytes */
typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite; /* 12 bytes */
typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
typedef struct { uint16_t count; uint16_t id; uint8_t pad[32]; } WeaponSpriteInfo; /* 36 bytes */
extern WeaponSpriteInfo gWeaponSpriteInfo[];
extern int WeaponGetPreviousID(int owner, int weapon);
extern int WeaponGetNextID(int owner, int weapon);
extern SpriteTemp *SpriteGetTemporary(int count);
extern void SpriteGetMulti(int id, int count, SpriteTemp *sprites);
extern void SpriteCreateMulti(MenuSprite *sprite, int count, SpriteTemp *sprites);
extern void SpriteShowMulti(void *display, MenuSprite *sprite);
extern void SpriteSetMultiXY(MenuSprite *sprite, int x, int y);

void iMakeWeaponMenuSprites(uint8_t *iface)
{
    WeaponMenu *menu = (WeaponMenu *)(iface + (2604 + PAL_HUD_SHIFT));
    uint8_t *info = *(uint8_t **)(iface + 32);
    int owner = *(int32_t *)info;
    int weapon = *(int32_t *)(info + 228);
    int i;
    int x;

    for (i = 2; i != -1; i--)
        weapon = WeaponGetPreviousID(owner, weapon);
    for (i = 0, x = -288; i < 7; i++, x += 96) {
        int count = gWeaponSpriteInfo[weapon].count;
        SpriteTemp *sprites = SpriteGetTemporary(count);
        int j;
        SpriteGetMulti(gWeaponSpriteInfo[weapon].id, count, sprites);
        for (j = 0; j < count; j++) {
            sprites[j].a = 0;
            sprites[j].b = 0;
        }
        SpriteCreateMulti(&menu->items[i], j, sprites);
        SpriteShowMulti(*(void **)(iface + 28), &menu->items[i]);
        SpriteSetMultiXY(&menu->items[i], x, *(int32_t *)(iface + 16) + 20);
        weapon = WeaponGetNextID(owner, weapon);
    }
}
