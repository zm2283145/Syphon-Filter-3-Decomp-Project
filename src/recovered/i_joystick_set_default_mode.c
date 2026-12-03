#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_set_default_mode.c; names from the SF2 SYPHON.MAP. */

void iJoystickSetDefaultMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickDefaultMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    unsigned int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][0][i] = mJoystickDefaultMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(0, player);
}
