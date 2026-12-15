/* PAL adaptation of src/recovered/menu_setup_sprite_pair.c. Address notes refer to the US source. */
/* SF3 retail MENU.OVL +0x5764. Recovered from the MENU2 counterpart.
 * MenuSetupSpritePair is a descriptive reconstruction name. */
#include <stdint.h>

typedef uint32_t SfAddress;

typedef struct MenuSprite44 {
    int32_t unknown0;
    int16_t x;
    int16_t unknown6;
    int16_t y;
    int16_t unknown10;
    int16_t z;
    int16_t unknown14;
    int32_t unknown16[5];
    int32_t mode;
    int32_t unknown40;
} MenuSprite44;
extern SfAddress menuBase_80117688;
extern void EGSTextureCreate(int32_t *work, SfAddress base);
extern void EGSTextureCreateSprite(int32_t *work, MenuSprite44 *sprite, int32_t a, int32_t b, int32_t c, int32_t d);
extern void MenuCallee_800F4098(int32_t a);
extern void EGSTextureLoad(int32_t *work);
extern void MenuCallee_8014C01C(int32_t a);

void MenuSetupSpritePair(int32_t index)
{
    int32_t work[12];
    MenuSprite44 *sprite;
    SfAddress base = menuBase_80117688;

    work[0] = base + (27764 + SF3_PAL_MENU_DELTA_B);
    sprite = (MenuSprite44 *)((uint8_t *)(uintptr_t)base + (index * 88 + 0x1DC74 + SF3_PAL_MENU_DELTA_B));
    EGSTextureCreate(work, base);
    EGSTextureCreateSprite(work, sprite, 0, 8, 0, 0);
    sprite[0].mode = 6;
    sprite[1] = sprite[0];
    sprite[0].y = 256;
    sprite[1].z += 2;
    sprite[1].x += 256;
    sprite[1].y -= 256;
    MenuCallee_800F4098(0);
    EGSTextureLoad(work);
    MenuCallee_8014C01C(1);
}
