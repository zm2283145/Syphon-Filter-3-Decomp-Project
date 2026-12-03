#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_small_fire_snd_start.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectSmallFireSndStart(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mSmallFireSndData, 2, 29, object);
}
