#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_song_control.c, SF2 retail 0x8008D59C); names from the SF2 SYPHON.MAP. */

void SysStopAllSongs(void)
{
    typedef struct { int32_t a; int32_t b; int32_t c; int32_t pad[3]; int32_t d; } SfLoopSong;
    extern uint8_t mSoundSystemInitFlag, mExciteShootFlag;
    extern int32_t mSndBankList[];
    extern int32_t mLoopSongUpdateCounter;
    extern SfLoopSong mLoopSongUpdateList[];
    extern void snd_StopAllSoundsInBank(int32_t);
    extern void sf_sound_periodic_reset(void);
    int32_t i;

    if (mSoundSystemInitFlag != 0) {
        for (i = 0; i < 6; i++) {
            if (i != 4 && mSndBankList[i] != 0)
                snd_StopAllSoundsInBank(mSndBankList[i]);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].a = -1;
            mLoopSongUpdateList[i].b = -1;
            mLoopSongUpdateList[i].c = 0;
            mLoopSongUpdateList[i].d = 0;
        }
        mLoopSongUpdateCounter = 0;
        mExciteShootFlag = 0;
        sf_sound_periodic_reset();
        snd_SetGlobalExcite(0);
    }
}
