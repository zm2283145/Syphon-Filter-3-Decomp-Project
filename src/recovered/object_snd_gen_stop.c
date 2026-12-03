#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_snd_gen_stop.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectSndGenStop(int object, unsigned char *sound)
{
    extern void SysStopSong(int, int);
    int song = sound[1] & 0x7f;
    if (song) {
        SysStopSong(object, song);
        sound[1] &= 0x80;
    }
}
