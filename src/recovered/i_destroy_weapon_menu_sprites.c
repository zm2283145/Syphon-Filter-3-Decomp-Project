/* iDestroyWeaponMenuSprites: name from the SF2 prototype SYPHON.MAP; menu layout is a guess. */
#include <stdint.h>
typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite; /* 12 bytes */
typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
extern void SpriteHideMulti(void *display, MenuSprite *sprite);
extern void SpriteDisposeTemporary(void *temp);
extern void SpriteDestroyMulti(MenuSprite *sprite);

void iDestroyWeaponMenuSprites(uint8_t *iface)
{
    WeaponMenu *menu = (WeaponMenu *)(iface + 2604);
    int i;

    for (i = 0; i < 7; i++) {
        MenuSprite *s = &menu->items[i];
        SpriteHideMulti(*(void **)(iface + 28), s);
        SpriteDisposeTemporary(s->temp);
        SpriteDestroyMulti(s);
    }
}


