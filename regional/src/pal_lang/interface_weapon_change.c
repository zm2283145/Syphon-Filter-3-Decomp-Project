/* Localized PAL version of src/recovered/interface_weapon_change.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_interface_weapon_change.c with SF3 field offsets/constants (2736->2740, 204->228, 2604->2608, 2600->2604, 2740->2744); names from the SF2 SYPHON.MAP. */

void InterfaceWeaponChange(char *iface)
{
    extern void SpriteHideMulti(int, char *);
    extern struct { char pad[8]; unsigned short count; unsigned short sprite; char pad2[24]; } gWeaponInfo[];
    extern void SpriteGetMulti(int, int, char *);
    extern void SpriteRecenterMulti(char *);
    extern void SpriteShowMulti(int, char *);
    extern void InterfaceWeaponDisplayUpdate(char *);
    extern void iInterfaceWeaponPlace(char *);
    char *multi = iface + (0xab4 + PAL_HUD_SHIFT);
    int weapon;
    unsigned short count;
    SpriteHideMulti(*(int *)(iface + 0x1c), multi);
    weapon = *(int *)(*(char **)(iface + 0x20) + 0xe4);
    *(int *)(iface + (0xa2c + PAL_HUD_SHIFT)) = weapon;
    count = gWeaponInfo[weapon].count;
    SpriteGetMulti(gWeaponInfo[weapon].sprite, count, iface + (0xa30 + PAL_HUD_SHIFT));
    *(int *)(iface + (0xab8 + PAL_HUD_SHIFT)) = count;
    SpriteRecenterMulti(multi);
    SpriteShowMulti(*(int *)(iface + 0x1c), multi);
    InterfaceWeaponDisplayUpdate(iface);
    iInterfaceWeaponPlace(iface);
}
