#include "sf3/recovered.h"

void EdgeGobjUpdateAfterDisplay(uint8_t *gobj)
{
    extern void iEdgeGobjExtractEdgesFromNearFaces(uint8_t *, uint8_t *);
#define EDGE_RELEASE(base, off) \
    { \
        int32_t id = *(int32_t *)((base) + (off)); \
        if (id != -1) { \
            uint8_t *owner = *(uint8_t **)(gobj + 0xC); \
            *(int32_t *)(owner + 0x154) = *(int32_t *)(owner + 0x154) & ~(1 << id); \
        } \
    }
    uint8_t *work = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0x120);
    int32_t first = *(int32_t *)(work + 0x30F4);
    uint8_t *edges = work + 0x30F4;

    *(int8_t *)(work + 0x37E4) = 0;
    *(int32_t *)(work + 0x45E4) = 0;
    if (first != -1) {
        uint8_t *owner = *(uint8_t **)(gobj + 0xC);
        *(int32_t *)(owner + 0x154) = *(int32_t *)(owner + 0x154) & ~(1 << first);
    }
    EDGE_RELEASE(work, 0x30FC)
    EDGE_RELEASE(work, 0x30F8)
    EDGE_RELEASE(work, 0x321C)
    EDGE_RELEASE(work, 0x3224)
    EDGE_RELEASE(work, 0x3220)
    EDGE_RELEASE(work, 0x3344)
    EDGE_RELEASE(work, 0x334C)
    EDGE_RELEASE(work, 0x3348)
    EDGE_RELEASE(work, 0x346C)
    EDGE_RELEASE(edges, 0x380)
    EDGE_RELEASE(edges, 0x37C)
    EDGE_RELEASE(edges, 0x4A0)
    EDGE_RELEASE(edges, 0x4A8)
    EDGE_RELEASE(edges, 0x4A4)
    EDGE_RELEASE(edges, 0x5C8)
    EDGE_RELEASE(edges, 0x5D0)
    EDGE_RELEASE(edges, 0x5CC)
#undef EDGE_RELEASE
    iEdgeGobjExtractEdgesFromNearFaces(gobj, edges);
}
