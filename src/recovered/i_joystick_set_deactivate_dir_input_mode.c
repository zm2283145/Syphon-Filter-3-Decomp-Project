/* iJoystickSetDeactivateDirInputMode: name by position from the SF2 prototype SYPHON.MAP (follows
 * iJoystickSetWeaponSelMode); copies the default button map into mode slot 7. */
#include <stdint.h>
struct btn { int32_t f[6]; };
extern struct btn mJoyBtnInfo[][8][16];

void iJoystickSetDeactivateDirInputMode(int player)
{
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][7][i] = mJoyBtnInfo[player][0][i];
}

