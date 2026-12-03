#include "sf3/recovered.h"

void PlayerBeatCASAnimCB(int id)
{
    extern short gSysInfo[];
    extern void SysPlaySong(int, int, SfAddress, int);
    extern void CASRequestAction(int, int);
    if (gSysInfo[0] == 1)
        SysPlaySong(0, 43, gGobjArray[(short)id], 0);
    CASRequestAction(*(int *)(gameObjectsInfo + (short)id * 76 + 0x30), 138);
    CASRequestAction((short)id, 141);
}
