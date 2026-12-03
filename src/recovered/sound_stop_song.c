#include "sf3/recovered.h"

/* mSndBankList, mLoopSongUpdateList and mLoopSongUpdateCounter are SF2
 * prototype SYPHON.MAP counterpart names; the 28-byte record view is authored. */
typedef struct SfLoopSongView {
    int32_t bank_00;
    int32_t sound_04;
    int32_t word_08;
    int32_t word_0c[3];
    int32_t word_18;
} SfLoopSongView;

extern SfAddress mSndBankList[];
extern SfLoopSongView mLoopSongUpdateList[];
extern int32_t mLoopSongUpdateCounter;

void snd_StopSound(SfAddress bank, uint32_t sound);
uint32_t snd_IsSoundALooper(SfAddress bank, uint32_t sound);

void SysStopSong(uint32_t bank, uint32_t sound)
{
    int32_t i;

    snd_StopSound(mSndBankList[bank], sound);
    if (snd_IsSoundALooper(mSndBankList[bank], sound)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank_00 == bank && mLoopSongUpdateList[i].sound_04 == sound) {
                mLoopSongUpdateList[i].bank_00 = -1;
                mLoopSongUpdateList[i].sound_04 = -1;
                mLoopSongUpdateList[i].word_08 = 0;
                mLoopSongUpdateList[i].word_18 = 0;
                mLoopSongUpdateCounter--;
                return;
            }
        }
    }
}
