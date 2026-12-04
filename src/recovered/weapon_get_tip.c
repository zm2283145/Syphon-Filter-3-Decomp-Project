#include "sf3/recovered.h"

/* WeaponGetTip: SYPHON.MAP name. Returns the world position of the muzzle of the weapon held by gobj: the weapon's
 * tip offset (gWeaponInfo +30/+31) is transformed by the hand bone matrix (model +24 -> +32, Y/Z axes flipped into the
 * static matrix sf_weapon_tip_matrix_801325c8) and translated by the bone position. Always returns 1. */
int WeaponGetTip(uint8_t *gobj, int32_t *tip)
{
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } TipMatrix;
    typedef struct { uint8_t pad[30]; int8_t y; int8_t z; uint8_t pad2[4]; } WeaponTipInfo;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern WeaponTipInfo gWeaponInfo[];
    extern TipMatrix sf_weapon_tip_matrix_801325c8;
    extern TipMatrix sf_weapon_tip_matrix_arg[] __asm__("sf_weapon_tip_matrix_801325c8+0");
    WeaponTipInfo *w;
    int16_t *src;
    int weapon;

    if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3f;
    w = &gWeaponInfo[weapon];
    tip[0] = 0;
    tip[1] = w->y;
    tip[2] = w->z;
    src = *(int16_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
    sf_weapon_tip_matrix_801325c8.m[0] = src[0];
    sf_weapon_tip_matrix_801325c8.m[1] = -src[1];
    sf_weapon_tip_matrix_801325c8.m[2] = src[2];
    sf_weapon_tip_matrix_801325c8.m[3] = -src[3];
    sf_weapon_tip_matrix_801325c8.m[4] = src[4];
    sf_weapon_tip_matrix_801325c8.m[5] = -src[5];
    sf_weapon_tip_matrix_801325c8.m[6] = src[6];
    sf_weapon_tip_matrix_801325c8.m[7] = -src[7];
    sf_weapon_tip_matrix_801325c8.m[8] = src[8];
    sf_weapon_tip_matrix_801325c8.t[0] = ((int32_t *)src)[5];
    sf_weapon_tip_matrix_801325c8.t[1] = -((int32_t *)src)[6];
    sf_weapon_tip_matrix_801325c8.t[2] = ((int32_t *)src)[7];
    ApplyMatrixLV(sf_weapon_tip_matrix_arg, tip, tip);
    tip[0] += sf_weapon_tip_matrix_801325c8.t[0];
    tip[1] += sf_weapon_tip_matrix_801325c8.t[1];
    tip[2] += sf_weapon_tip_matrix_801325c8.t[2];
    return 1;
}

