#include <stdint.h>

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} DoorDetail;

typedef struct {
    uint8_t flags;
    uint8_t reserved[7];
    DoorDetail *detail;
} DoorObject;

extern int16_t ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjDorpStartSongs(DoorObject *door, int32_t a, int32_t b)
{
    int32_t source = (int32_t)(uintptr_t)door;

    if (door->flags & 1)
        door->detail->flags |= 64;

    ObjectPlaySong(a, b, 0, 0, -1, source, 0);
    ObjectPlaySong(a, b, 1, 0, -1, source, 0);
}
