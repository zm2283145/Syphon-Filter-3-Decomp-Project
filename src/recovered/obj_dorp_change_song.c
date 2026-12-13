#include <stdint.h>

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} DoorDetail;

typedef struct {
    uint8_t flags;
    uint8_t reserved[1];
    uint16_t id;
    uint8_t reserved2[4];
    DoorDetail *detail;
} DoorObject;

extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void ObjectStopSong(int32_t, int32_t, int32_t, int32_t, int32_t);
extern int16_t ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjDorpChangeSong(DoorObject *door, int32_t a, int32_t b)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, door->id | 0xA0000, 0, 0, 0);
    if (!(door->flags & 1))
        door->detail->flags &= (uint8_t)~64;
    ObjectStopSong(a, b, 1, 0, -1);
    ObjectPlaySong(a, b, 2, 0, -1, (int32_t)(uintptr_t)door, 0);
}
