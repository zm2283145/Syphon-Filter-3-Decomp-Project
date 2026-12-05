/* SF3 retail BIN/TITLE2.OVL +0xAA90..+0xAD40: iModifyMpMain and iModifyMpOptions,
 * written from the retail disassembly (no SF1/SF2 source). Names come from SF3's
 * mMpModes[0]/[1] modify slots, which match SF2's mMpModes layout. The two
 * routines are contiguous and form one 688-byte .text allocation. */
#include "sf2/recovered.h"

void iModifyMpMain(int32_t player, int32_t dir)
{
    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern void Title2InitializeMpMain_B144(int32_t player);
    extern void iChangeMpGeneric(int, int, int);
    uint8_t *arena;
    int32_t delta;

    delta = -1;
    arena = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (*arena + delta < 0) {
            *arena = delta + 10;
        } else {
            *arena += delta;
            if (*arena >= 10)
                *arena = 0;
        }
        break;
    case 1:
        if (gMpGameInfo[137] + delta < 0) {
            gMpGameInfo[137] = 99;
        } else {
            gMpGameInfo[137] += delta;
            if (gMpGameInfo[137] >= 100)
                gMpGameInfo[137] = 0;
        }
        break;
    case 2:
        break;
    }
    Title2InitializeMpMain_B144(player);
    iChangeMpGeneric(player, mCurItem[player], 0);
}

void iModifyMpOptions(int32_t player, int32_t dir)
{
    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern uint8_t gSplitVertical;
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void iInitializeMpOptions(int32_t player);
    extern void iChangeMpOptions(int32_t player, int32_t option);
    uint8_t *info;
    int32_t delta;

    delta = -1;
    info = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (dir == 1)
            info[4] |= 1;
        else
            info[4] &= ~1;
        break;
    case 1:
        if (dir == 1)
            gSplitVertical = 1;
        else
            gSplitVertical = 0;
        break;
    case 2:
        if (info[5] + delta > 0 && info[5] + delta < 128)
            info[5] += delta;
        SysSoundSetMasterVolume(0, info[5]);
        break;
    case 3:
        if (info[6] + delta > 0 && info[6] + delta < 128)
            info[6] += delta;
        SysSoundSetMasterVolume(1, info[6]);
        break;
    case 4:
        if (info[7] + delta > 0 && info[7] + delta < 128)
            info[7] += delta;
        SysSoundSetMasterVolume(2, info[7]);
        break;
    case 5:
        SysSoundSetStereoFlag(dir == 1);
        break;
    }
    iInitializeMpOptions(player);
    iChangeMpOptions(player, mCurItem[player]);
}
