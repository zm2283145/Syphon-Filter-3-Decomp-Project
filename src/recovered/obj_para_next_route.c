#include <stdint.h>

typedef struct {
    int32_t count;
} ParaPath8;

typedef struct {
    int16_t v[3];
    int16_t flags;
    int8_t next;
    uint8_t pad[3];
} ParaPoint12;

int32_t SF3ObjParaNextRoutePoint(const void *path, int32_t mode, int32_t index)
{
    switch (mode) {
    case 1:
        if (index != ((const ParaPath8 *)path)->count - 1)
            return index + 1;
        break;
    case 2:
        return ((const ParaPoint12 *)path)[index].next;
    }
    return -1;
}
