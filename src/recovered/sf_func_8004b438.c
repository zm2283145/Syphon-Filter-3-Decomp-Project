#include "sf3/recovered.h"

/* sf_func_8004B438: no MAP name (SF3 sniper-mode routine next to SniperCheckLOS; name unknown). Runs the sniper LOS
 * check (0x8004AC88), reads the two aim values at +1956 / +2004 of the view's aim record (when the record's +1948 mode
 * word is set, retail copies the whole 16-byte record into the 4-byte locals - an original stack overrun that only
 * happens in that mode), sets gobj info +944 to 0 when both are zero and the joystick state bit (0x1E00 >> state) is
 * set, else 1, then requests CAS action 43 unless the current weapon (player +228 or game-object table +36 & 0x3F) is
 * 0, 29-32 or has no pickup ammo, and always action 6. Fresh C from the disassembly (gcc-2.7.2-psx). Field names are
 * authored. */

typedef struct SfSniperQuad { int32_t a, b, c, d; } SfSniperQuad;
typedef struct SfSniperPickup { uint8_t ammo_00; uint8_t pad_01[35]; } SfSniperPickup;

extern uint8_t *sfSniperPlayer1 __asm__("gPlayerInfo");
extern uint8_t *sfSniperPlayer2 __asm__("sf_gPlayer2Info");
extern SfSniperPickup gWeaponPickupAmmo[];
extern void sf_func_8004AC88(uint8_t *gobj);
extern void CASRequestAction(int32_t id, int32_t action);

void sf_func_8004B438(uint8_t *gobj)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int32_t active = *(int32_t *)(info + 540);
    uint8_t *view = *(uint8_t **)(info + 248);
    uint8_t *joy = *(uint8_t **)(info + 244);
    int32_t x;
    int32_t y;
    uint8_t *aim;
    int32_t weapon;
    int32_t skip;

    if (active != 0) {
    sf_func_8004AC88(gobj);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        x = *(int32_t *)(aim + 1956);
    else /* retail copies the whole 16-byte record into the 4-byte local (overruns y and the save area) */
        *(SfSniperQuad *)&x = *(SfSniperQuad *)(aim + 1956);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        y = *(int32_t *)(aim + 2004);
    else
        *(SfSniperQuad *)&y = *(SfSniperQuad *)(aim + 2004);
    if (x == 0 && y == 0 && ((0x1E00 >> *(int32_t *)(joy + 472)) & 1))
        (*(uint8_t **)(gobj + 32))[944] = 0;
    else
        (*(uint8_t **)(gobj + 32))[944] = 1;
    if (gobj == sfSniperPlayer1 || gobj == sfSniperPlayer2)
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    skip = 0;
    if (weapon == 0 || (uint32_t)(weapon - 29) < 2 || gWeaponPickupAmmo[weapon].ammo_00 == 0 || (uint32_t)(weapon - 31) < 2)
        skip = 1;
    if (!skip)
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    CASRequestAction(*(int16_t *)(gobj + 2), 6);
    } else
        info[944] = 1;
}
