#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_set_weapon_sel_mode.c; names from the SF2 SYPHON.MAP. */

void iJoystickSetWeaponSelMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickWeaponSelectMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][6][i] = mJoystickWeaponSelectMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(6, player);
}
