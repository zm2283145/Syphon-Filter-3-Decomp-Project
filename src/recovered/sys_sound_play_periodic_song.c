#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_periodic_song.c, SF2 retail 0x8008EAB8); names from the SF2 SYPHON.MAP. */

void SysSoundPlayPeriodicSong(int32_t bank, int32_t song, int32_t gobj, int32_t pos)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    extern int32_t gSystemTick_far[];
    mPeriodicSndBankIndex = bank;
    mPeriodicSongIndex = song;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = 6;
    mPeriodicGobj = gobj;
    mPeriodicPos = pos;
    mPeriodicTick = gSystemTick_far[0];
}
