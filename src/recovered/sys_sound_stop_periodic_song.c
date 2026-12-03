#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_periodic_song.c, SF2 retail 0x8008EAE8); names from the SF2 SYPHON.MAP. */

void SysSoundStopPeriodicSong(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern uint8_t mPeriodicSongFlag;
    extern void SysStopSong(int32_t, int32_t);
    extern void sf_sound_periodic_reset(void);
    mPeriodicDelay = -1;
    if (mPeriodicSongFlag == 1)
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    sf_sound_periodic_reset();
}
