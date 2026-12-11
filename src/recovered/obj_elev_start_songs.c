#include <stdint.h>

extern int16_t ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjElevStartSongs(int32_t source, int32_t a, int32_t b)
{
    ObjectPlaySong(a, b, 0, 0, -1, source, 0);
    ObjectPlaySong(a, b, 1, 0, 41, source, 0);
}
