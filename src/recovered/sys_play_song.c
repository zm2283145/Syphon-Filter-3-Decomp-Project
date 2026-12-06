#include "sf3/recovered.h"

/* SysPlaySong: SYPHON.MAP prototype name (opcode shape 0.981; callers already link to SysPlaySong at 0x8008FA58).
 * Plays sound 'sound' of bank 'bank' and returns its voice id (or -1): bank 3 is played at once with default
 * volume/pan; otherwise a 5-entry throttle table (D_801389B0: bank, first/last sound, last play tick, minimum delay)
 * refuses a sound replayed too soon; volume and pan come from iSndCalcVolPan for the emitting object / position; a
 * silent non-looping sound is not started; a looping sound started for an object or position is entered into the first
 * free slot of mLoopSongUpdateList (position copied, its flag word set) and mLoopSongUpdateCounter is incremented.
 * Fresh C by claude match-main round 10; the throttle-table record and field names are authored. */

typedef struct SfSongPos { int32_t x, y, z, flag; } SfSongPos;
typedef struct SfLoopSong { int32_t bank; int32_t sound; void *gobj; SfSongPos pos; } SfLoopSong;
typedef struct SfSongThrottle { int8_t bank; int8_t first; int8_t last; int8_t pad; uint32_t time; uint32_t delay; } SfSongThrottle;

extern SfAddress mSndBankList[];
extern SfLoopSong mLoopSongUpdateList[8];
extern int32_t mLoopSongUpdateCounter;
extern SfSongThrottle D_801389B0[5];
extern int32_t snd_PlaySoundVolPan(SfAddress bank, int32_t sound, int32_t vol, int32_t pan);
extern uint32_t snd_IsSoundALooper(SfAddress bank, uint32_t sound);
extern void iSndCalcVolPan(int32_t bank, int32_t sound, void *gobj, SfSongPos *pos, int16_t *vol, int16_t *pan);

int16_t SysPlaySong(int32_t bank, int32_t sound, void *gobj, SfSongPos *pos)
{
    int16_t vol;
    int16_t pan;
    int16_t id;
    int32_t i;
    uint32_t now;
    SfSongThrottle *t;

    if (bank == 3) {
        snd_PlaySoundVolPan(mSndBankList[3], sound, -2, -2);
        return -1;
    }
    i = 0;
    now = gSystemTick[0];
    t = D_801389B0;
    for (; i < 5; i++) {
        if (t[i].bank == bank && sound >= t[i].first && sound <= t[i].last) {
            if (now - t[i].time <= t[i].delay)
                return -1;
            D_801389B0[i].time = now;
            break;
        }
    }
    iSndCalcVolPan(bank, sound, gobj, pos, &vol, &pan);
    if (vol == 0 && !snd_IsSoundALooper(mSndBankList[bank], sound))
        return -1;
    id = snd_PlaySoundVolPan(mSndBankList[bank], sound, vol, pan);
    if (id == -1)
        id = sound;
    if ((gobj != 0 || pos != 0) && snd_IsSoundALooper(mSndBankList[bank], id)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank == -1) {
                mLoopSongUpdateList[i].bank = bank;
                mLoopSongUpdateList[i].sound = id;
                mLoopSongUpdateList[i].gobj = gobj;
                if (pos != 0) {
                    mLoopSongUpdateList[i].pos = *pos;
                    mLoopSongUpdateList[i].pos.flag = 1;
                }
                mLoopSongUpdateCounter++;
                break;
            }
        }
    }
    return id;
}
