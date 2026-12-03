#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_wrappers.c, SF2 retail 0x8008E990); names from the SF2 SYPHON.MAP. */

void SysSoundUpdate(void)
{
    typedef struct SfLoopSongView {
        int32_t bank;
        int32_t song;
        int32_t word_08;
        int32_t position_0c[3];
        int32_t word_18;
    } SfLoopSongView;
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern uint32_t mPeriodicDelay;
    extern uint32_t mPeriodicTick;
    extern void SoundProcessThreat(void);
    extern void SysSetSongVolPan(int32_t bank, int32_t song, int32_t gobj, int32_t *position, int32_t volume, int32_t pan);
    extern void iSoundPlayPeriodicSongCB(void);
    int32_t i;
    int32_t *position;
    SoundProcessThreat();
    if (mLoopSongUpdateCounter != 0) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank != -1) {
                position = 0;
                if (mLoopSongUpdateList[i].word_18) {
                    position = mLoopSongUpdateList[i].position_0c;
                }
                SysSetSongVolPan(mLoopSongUpdateList[i].bank, mLoopSongUpdateList[i].song, mLoopSongUpdateList[i].word_08, position, -1, -1);
            }
        }
    }
    if (mPeriodicDelay != (uint32_t)-1 && mPeriodicDelay < gSystemTick[0] - mPeriodicTick) {
        iSoundPlayPeriodicSongCB();
    }
}
