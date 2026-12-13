#include <stdint.h>

extern void ObjectStopSong(int32_t, int32_t, int32_t, int32_t, int32_t);
extern int16_t ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjElevChangeSong(int32_t source, int32_t a, int32_t b)
{
    ObjectStopSong(a, b, 1, 0, 41);
    ObjectPlaySong(a, b, 2, 0, 42, source, 0);
}
