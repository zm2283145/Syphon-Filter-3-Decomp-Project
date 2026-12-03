#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_periodic_song.c, SF2 retail 0x8008EA90); names from the SF2 SYPHON.MAP. */

/* Authored name: no SYPHON.MAP counterpart (retail-only periodic-song reset). */
void sf_sound_periodic_reset(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    mPeriodicSndBankIndex = 0;
    mPeriodicSongIndex = 0;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = -1;
    mPeriodicTick = 0;
    mPeriodicGobj = 0;
    mPeriodicPos = 0;
}
