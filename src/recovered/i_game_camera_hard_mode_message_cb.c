#include <stdint.h>

/* iGameCameraHardModeMessageCB (name is a GUESS: SF3-only routine with no SF2 SYPHON.MAP counterpart; its address is
 * stored by a level overlay as a callback). On hard difficulty and for levels below 19 it shows string 0 of the
 * string table as an interface message (time 80). */
void iGameCameraHardModeMessageCB(void)
{
    extern uint8_t gDifficultyHard;
    extern int16_t gSysInfo;
    extern int32_t gStringTable[];
    extern int InterfaceMessage(int, int, int);

    if (gDifficultyHard && gSysInfo < 19)
        InterfaceMessage(0, gStringTable[0], 80);
}