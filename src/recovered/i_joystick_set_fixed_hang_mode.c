/* iJoystickSetFixedMode / iJoystickSetHangMode: names by position from the SF2 prototype SYPHON.MAP (the two
 * routines between iJoystickSetDefaultMode and iJoystickSetSniperMode); each copies the default button map
 * (mode 0) into its own mode slot. */
#include <stdint.h>
struct btn { int32_t f[6]; };
extern struct btn mJoyBtnInfo[][8][16];

void iJoystickSetFixedMode(int player)
{
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][1][i] = mJoyBtnInfo[player][0][i];
}

void iJoystickSetHangMode(int player)
{
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][3][i] = mJoyBtnInfo[player][0][i];
}

