#include "sf3/recovered.h"

/* iSoundPlayPeriodicSongCB: SYPHON.MAP name (SF2 counterpart, ported from SF2 main-b). Periodic song callback. */

void iSoundPlayPeriodicSongCB(void)
{
    extern uint8_t mPeriodicSongFlag;
    extern int32_t mPeriodicSndBankIndex;
    extern int32_t mPeriodicSongIndex;
    extern int32_t mPeriodicGobj;
    extern int32_t mPeriodicPos;
    extern int32_t mPeriodicDelay;
    extern int32_t mPeriodicTick;
    extern int32_t tick_now __asm__("gSystemTick");
    extern void SysStopSong(int32_t bank, int32_t song);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t gobj, int32_t pos);
    extern int rand(void);
    int32_t delay, r;

    r = rand() % 12;
    delay = r + 6;
    if (mPeriodicSongFlag == 1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
        if (rand() % 10 >= 6)
            delay = rand() % 5 + 1;
    } else {
        SysPlaySong(mPeriodicSndBankIndex, mPeriodicSongIndex, mPeriodicGobj, mPeriodicPos);
    }
    mPeriodicDelay = delay;
    mPeriodicTick = tick_now;
    mPeriodicSongFlag ^= 1;
}
