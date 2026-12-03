#include "sf3/recovered.h"

/* SysStopSound: SYPHON.MAP name by position (between SysFlushXA and iSndCalcVolPan) with the same SF2 references (mSoundSystemInitFlag, mSndBankList, snd_RemoveBank, mSndMMD/mMMD, snd_UnregisterMIDI, mLoopSongUpdateList, mLoopSongUpdateCounter); SF3 also clears one more gp word (sf3_loop_song_extra, authored name). */

/* mSoundSystemInitFlag, mSndBankList, mSndMMD, mMMD, mLoopSongUpdateList and mLoopSongUpdateCounter are SF2
 * prototype SYPHON.MAP counterpart names; sf3_loop_song_extra (gp word cleared only by SF3) is authored. */
typedef struct SfLoopSongView {
    int32_t bank_00;
    int32_t sound_04;
    int32_t word_08;
    int32_t word_0c[3];
    int32_t word_18;
} SfLoopSongView;

extern uint8_t mSoundSystemInitFlag;
extern SfAddress mSndBankList[];
extern SfAddress mSndMMD;
extern SfAddress mMMD;
extern SfLoopSongView mLoopSongUpdateList[];
extern int32_t mLoopSongUpdateCounter;
extern int32_t sf3_loop_song_extra;

void snd_RemoveBank(uint8_t *bank);
void snd_UnregisterMIDI(uint8_t *block);

void SysStopSound(void)
{
    int32_t i;

    if (mSoundSystemInitFlag) {
        for (i = 0; i < 4; i++) {
            snd_RemoveBank((uint8_t *)mSndBankList[i]);
        }
        if (mSndMMD) {
            snd_UnregisterMIDI((uint8_t *)mSndMMD);
        }
        if (mMMD) {
            snd_UnregisterMIDI((uint8_t *)mMMD);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].bank_00 = -1;
            mLoopSongUpdateList[i].sound_04 = -1;
            mLoopSongUpdateList[i].word_08 = 0;
            mLoopSongUpdateList[i].word_18 = 0;
        }
        mLoopSongUpdateCounter = 0;
        sf3_loop_song_extra = 0;
        mSoundSystemInitFlag = 0;
    }
}