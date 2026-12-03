#include "sf3/recovered.h"

/* SysJoystickInit: SF2 SYPHON.MAP name (same slot: right after iJoystickSetDeactivateDirInputMode in both games). SF3
 * runs it per player: resets gDemoJoyIndex (SF2 name of the gp word), fills each player's control-mapping table
 * (gPlayerInfo[i] +244, entry gJoyMap[i][j] + 7 = j for the 9 actions) and re-installs the six joystick modes. */
void SysJoystickInit(void)
{
    extern int32_t gDemoJoyIndex;
    extern int32_t gJoyMap[2][9];
    extern uint8_t gPlayerInfo[2856];
    extern void iJoystickSetDefaultMode(int32_t player);
    extern void iJoystickSetFixedMode(int32_t player);
    extern void iJoystickSetHangMode(int32_t player);
    extern void iJoystickSetSniperMode(int32_t player);
    extern void iJoystickSetWeaponSelMode(int32_t player);
    extern void iJoystickSetDeactivateDirInputMode(int32_t player);
    int32_t i;
    int32_t off;
    int32_t *map;

    gDemoJoyIndex = -1;
    for (i = 0, map = gJoyMap[0], off = 0; i < 2; i++, off += 1428) {
        int32_t *table = *(int32_t **)(gPlayerInfo + off + 244);
        if (table != NULL) {
            int32_t j;
            for (j = 0; j < 9; j++)
                table[map[j] + 7] = j;
        }
        iJoystickSetDefaultMode(i);
        iJoystickSetFixedMode(i);
        iJoystickSetHangMode(i);
        iJoystickSetSniperMode(i);
        iJoystickSetWeaponSelMode(i);
        iJoystickSetDeactivateDirInputMode(i);
        map += 9;
    }
}