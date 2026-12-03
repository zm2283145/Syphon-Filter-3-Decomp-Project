#include "sf3/recovered.h"

/* mPeriodicDelay, mPeriodicSndBankIndex and mPeriodicSongIndex are SF2
 * prototype SYPHON.MAP counterpart names. */
extern int32_t mPeriodicDelay;
extern uint32_t mPeriodicSndBankIndex;
extern uint32_t mPeriodicSongIndex;

void SysStopSong(uint32_t bank, uint32_t song);
void snd_PauseAllSound(void);
void snd_UnpauseAllSound(void);

void SysPauseSound(uint8_t pause)
{
    if (mPeriodicDelay != -1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    }
    if (pause) {
        snd_PauseAllSound();
    } else {
        snd_UnpauseAllSound();
    }
}
