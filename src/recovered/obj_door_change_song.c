#include <stdint.h>

typedef struct DoorSongObject {
    uint8_t reserved[2];
    uint16_t id;
} DoorObject;

extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void ObjectStopSong(int32_t, int32_t, int32_t, int32_t, int32_t);
extern int16_t ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjDoorChangeSong(DoorObject *door, int32_t a, int32_t b)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, door->id | 0xA0000, 0, 0, 0);
    ObjectStopSong(a, b, 1, -1, -1);
    ObjectPlaySong(a, b, 2, -1, -1, (int32_t)(uintptr_t)door, 0);
}
