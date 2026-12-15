/* Localized PAL version of src/recovered/interface_weapon_select.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* SF3 MAIN 0x8005E8B8: ported from SF2 src/recovered/sf2_sweep_round12.c (InterfaceWeaponSelect) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 layout: interface fields from +0x64 sit 4 bytes later, the gobj sub-object weapon/joystick fields are at +0xE4/+0xF4 (SF2 +0xCC/+0xDC) and the select-next/previous codes are 41/42 (SF2 35/36).
 * Renamed SF2-address labels: D_8011F144->D_80121E68. */
#include "sf2/recovered.h"

/* InterfaceWeaponSelect: Drives the HUD weapon-select menu: opens and closes it, scrolls the weapon sprites and commits the selected weapon. */
void InterfaceWeaponSelect(uint8_t *iface, int32_t open, int32_t dir)
{
    typedef struct { int16_t x; uint8_t rest[10]; } Spr;
    extern uint8_t D_80121E68[4];
    extern int32_t JoystickSetMode(uint8_t *joy, int32_t mode);
    extern void WeaponSelect(uint8_t *gobj, int32_t mode, int32_t quiet);
    extern void InterfaceWeaponDisplayUpdate(uint8_t *iface);
    extern void SpriteHideMulti(uint8_t *display, uint8_t *multi);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iRotateWeaponMenu(uint8_t *iface, int32_t dir);
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iDeleteDoodads(uint8_t *iface);
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void InterfaceWeaponChange(uint8_t *iface);
    uint8_t *gobj = **(uint8_t ***)(iface + 0x20);
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF4);
    uint8_t *m = iface + (0xA2C + PAL_HUD_SHIFT);
    int32_t state;
    int32_t d;
    int32_t n;
    int32_t weapon;
    int32_t ok;

    if ((int32_t)WeaponNumAvailable(gobj) < 2)
        return;
    if ((uint8_t)open && (*(int32_t *)(iface + (0xB24 + PAL_HUD_SHIFT)) == -5 ||
                          *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF4) + 8) != 6))
        *(int32_t *)(iface + (0xB7C + PAL_HUD_SHIFT)) = JoystickSetMode(joy, 6);
    if (*(int32_t *)(m + 0xF8) <= 0) {
        if (*(int32_t *)(iface + (0xCCC + PAL_HUD_SHIFT))) {
            ok = 1;
            goto have;
        }
        if (*(int32_t *)(iface + (0x102C + PAL_HUD_SHIFT))) {
            ok = 1;
            goto have;
        }
    }
    ok = *(int32_t *)(iface + 0x68) != 1;
have:
    if (ok) {
        state = *(int32_t *)(m + 0xF8);
        if (state <= 0) {
            if (!(uint8_t)open) {
            if (state < -4)
                return;
            WeaponSelect(gobj, 41, 0);
            *(int32_t *)m = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
            InterfaceWeaponDisplayUpdate(iface);
            *(int32_t *)(m + 0xF8) = -5;
            if (*(int32_t *)(m + 0x150) != 6)
                *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
            return;
            }
            if (state < 0)
                *(int32_t *)(m + 0xF8) = state + 1;
            return;
        }
        open = 0;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state >= 0) {
        if ((uint8_t)open) {
            if (state == 0) {
                EGSDisplayBuildLineF(iface + (0xCCC + PAL_HUD_SHIFT), 0x808080, ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xC8);
                EGSDisplayBuildLineF(iface + (0xCE4 + PAL_HUD_SHIFT), 0x808080, ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xC8);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0xCCC + PAL_HUD_SHIFT));
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0xCE4 + PAL_HUD_SHIFT));
                EGSDisplayBuildPoly4F(iface + (0x102C + PAL_HUD_SHIFT), 0x503028, ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xC8,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xC8);
                EGSDisplayBuildPoly4F(iface + (0x104C + PAL_HUD_SHIFT), 0x503028, ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0x30,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0x30);
                iface[(0x103B + PAL_HUD_SHIFT)] |= 2;
                iface[(0x105B + PAL_HUD_SHIFT)] |= 2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0x102C + PAL_HUD_SHIFT));
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0x104C + PAL_HUD_SHIFT));
                SpriteHideMulti(*(uint8_t **)(iface + 0x1C), iface + (0xAB4 + PAL_HUD_SHIFT));
                iMakeWeaponMenuSprites(iface);
                *(int32_t *)(m + 0xF4) = TextReplaceString(*(int32_t *)(m + 0xF4), D_80121E68);
            }
            if (*(int16_t *)(m + 0x120) != 0) {
                d = *(int16_t *)(m + 0x120);
                if ((uint32_t)(d + 32) > 64)
                    d >>= 2;
                else
                    d >>= 1;
                if (d == 0) {
                    d = -1;
                    if (*(int16_t *)(m + 0x120) > 0)
                        d = 1;
                }
                for (n = 0; n < 7; n++)
                    SpriteSetMultiXY((SfSpriteMulti *)(m + 0xFC + n * 12), ((Spr *)(m + 0xFC))[n].x - d,
                                     *(int32_t *)(iface + 0x10) + 20);
            }
            if (dir != 0) {
                for (n = dir; n > 0; n--)
                    WeaponSelect(gobj, 41, 1);
                for (; n < 0; n++)
                    WeaponSelect(gobj, 42, 1);
                iRotateWeaponMenu(iface, dir);
            }
        } else if (state > 0) {
            iDestroyWeaponMenuSprites(iface);
            iDeleteDoodads(iface);
        }
    }
    if ((uint8_t)open) {
        *(int32_t *)(m + 0xF8) += 1;
        return;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state < -4)
        return;
    if (state < 2) {
        WeaponSelect(gobj, 41, 0);
    } else {
        weapon = *(int32_t *)(*(uint8_t **)(iface + 0x20) + 0xE4);
        if (weapon != *(int32_t *)m) {
            WeaponReload(gobj, weapon);
            CASRequestAction(*(int16_t *)(gobj + 2), 38);
        }
    }
    *(int32_t *)(m + 0xF8) = -5;
    InterfaceWeaponChange(iface);
    if (*(int32_t *)(m + 0x150) != 6)
        *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
}
