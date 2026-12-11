#include <stdint.h>

typedef struct {
    int16_t v[3];
    int16_t pad;
} ParaPoint8;

typedef struct {
    int16_t v[3];
    int16_t flags;
    int8_t next;
    uint8_t pad[3];
} ParaPoint12;

typedef struct {
    int32_t count;
    const ParaPoint8 *points;
} ParaPath8;

void SF3ObjParaReadRoutePoint(const void *path, int32_t mode, int32_t index, volatile int32_t *out)
{
    register const void *base __asm__("$4") = path;

    __asm__ ("" : "=r"(base) : "0"(base));
    switch (mode) {
    case 1: {
        const ParaPath8 *p = base;
        const ParaPoint8 * volatile const *points = &p->points;
        out[0] = (*points)[index].v[0];
        __asm__ volatile ("" : : : "memory");
        out[1] = (*points)[index].v[1];
        __asm__ volatile ("" : : : "memory");
        out[2] = (*points)[index].v[2];
        break;
    }
    case 2: {
        const ParaPoint12 *p = base;
        int32_t *output = (int32_t *)out;
        output[0] = p[index].v[0];
        __asm__ volatile ("" : : : "memory");
        output[1] = p[index].v[1];
        __asm__ volatile ("" : : : "memory");
        output[2] = p[index].v[2];
        break;
    }
    }
}
