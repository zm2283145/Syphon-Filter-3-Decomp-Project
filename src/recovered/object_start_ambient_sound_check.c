#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_start_ambient_sound_check.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectStartAmbientSoundCheck(int a, int b, int c, int d, int e)
{
    extern void ObjectPlaySong(int, int, int, int, int, int, int);
    ObjectPlaySong(a, b, c, -1, -1, d, e);
}
