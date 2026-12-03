#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_stop_ambient_sound_check.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectStopAmbientSoundCheck(int a, int b, int c)
{
    extern void ObjectStopSong(int, int, int, int, int);
    ObjectStopSong(a, b, c, -1, -1);
}
