#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_sound_block_loop_start.c; names from the SF2 SYPHON.MAP. */

void ObjectSoundBlockLoopStart(int *block, int a, int b, short *object)
{
    extern void iObjectSoundBlockLoopCallback();
    extern void SysExeTickQueueTimer(void *, int, int *);
    int count;
    int i;
    block[14] = a;
    block[15] = b;
    if (block[1] == 12)
        return;
    count = block[1];
    for (i = 0; i < count; i++) {
        if (block[i + 2] == object[1])
            return;
    }
    block[count + 2] = object[1];
    block[1]++;
    SysExeTickQueueTimer(iObjectSoundBlockLoopCallback, 1, block);
}
