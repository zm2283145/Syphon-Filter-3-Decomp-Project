#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_object_sound_block_loop_stop_all.c; names from the SF2 SYPHON.MAP. */

void iObjectSoundBlockLoopStopAll(int *block)
{
    extern void ObjectSndGenStop(int, unsigned char *);
    int count = block[1];
    int i;
    for (i = 0; i < count; i++) {
        unsigned char *gobj = (unsigned char *)gGobjArray[block[i + 2]];
        if (gobj[1] & 0x7f) {
            ObjectSndGenStop(block[14], gobj);
            block[i + 2] = -1;
        }
    }
    block[1] = 0;
}
