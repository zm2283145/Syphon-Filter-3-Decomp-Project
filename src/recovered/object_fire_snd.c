/* Fire loop sound helpers: names from the SF2 prototype SYPHON.MAP; bodies follow the SF2 sources
 * (sf2_object_*_fire_snd_*.c) with SF3 sound ids (med fire 31, big fire song 35). */
#include <stdint.h>

extern unsigned char gUsingSndBigFire;
extern char mSmallFireSndData[];
extern char mMedFireSndData[];
extern void ObjectSoundBlockLoopStart(char *, int, int, int);
extern void ObjectSoundBlockLoopStop(char *, int);
extern void iObjectSoundBlockLoopStopAll(char *);
extern void SysPlaySong(int, int, int, int);
extern void SysStopSong(int, int);

void ObjectSmallFireSndStop(int object)
{
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStop(mSmallFireSndData, object);
}

void ObjectMedFireSndStart(int object)
{
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mMedFireSndData, 0, 31, object);
}

void ObjectMedFireSndStop(int object)
{
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStop(mMedFireSndData, object);
}

void ObjectBigFireSndStart(void)
{
    if (!gUsingSndBigFire) {
        iObjectSoundBlockLoopStopAll(mSmallFireSndData);
        iObjectSoundBlockLoopStopAll(mMedFireSndData);
        gUsingSndBigFire = 1;
        SysPlaySong(0, 35, 0, 0);
    }
}

void ObjectBigFireSndStop(void)
{
    if (gUsingSndBigFire) {
        gUsingSndBigFire = 0;
        SysStopSong(0, 35);
    }
}

