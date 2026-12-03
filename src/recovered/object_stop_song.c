#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_stop_song.c, adapted to SF3 (periodic song id 13->0); names from the SF2 SYPHON.MAP. */

void ObjectStopSong(int a, int b, int c, int owner, int song)
{
    extern void ObjectGetSong(int, int, int, int *, int *);
    extern void SysStopSong(int, int);
    extern void SysSoundStopPeriodicSong(int, int);
    ObjectGetSong(a, b, c, &owner, &song);
    if (owner != 0 || song != 0) {
        if (song != -1)
            SysStopSong(owner, song);
    } else {
        SysSoundStopPeriodicSong(0, 0);
    }
}
