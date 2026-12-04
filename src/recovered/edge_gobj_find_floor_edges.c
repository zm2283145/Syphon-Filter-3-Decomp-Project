#include "sf3/recovered.h"

/* iEdgeGobjFindFloorEdgesAndPutUpFakePolys: SYPHON.MAP name by position (between iFriendlyGobjPutUpFakeEdgePolys and iFriendlyGobjHandleEdges0, same 328-byte size and callees as the SF2 prototype; 0x800BCB14 = iFriendlyGobjGetEdge0 by the same SF2 reference). Tagged bit test as the static inline used by iFriendlyGobjHandleEdges. */

/* iEdgeGobjFindFloorEdgesAndPutUpFakePolys: SYPHON.MAP name by position (between iFriendlyGobjPutUpFakeEdgePolys and
 * iFriendlyGobjHandleEdges0, same 328-byte size and callees as the SF2 prototype: iFriendlyGobjGetEdge0 for each
 * edge record (116 bytes from +0x758), then iFriendlyGobjPutUpFakeEdgePolys). Model types 4/10/12 and the model's
 * bit flags 12 and 15 select the simple mode. */
static inline uint8_t iBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}
extern void iFriendlyGobjGetEdge0(uint8_t *gobj, uint8_t *edges, uint8_t *edge, uint8_t simple);
extern void iFriendlyGobjPutUpFakeEdgePolys(uint8_t *gobj, uint8_t *edges, int32_t simple);

void iEdgeGobjFindFloorEdgesAndPutUpFakePolys(uint8_t *gobj, uint8_t *edges)
{
    uint8_t *model = *(uint8_t **)(gobj + 16);
    uint8_t simple = 0;
    int32_t i;

    if (model[12] == 4 || iBitArrayTest((uint32_t *)model, 12) || model[12] == 10 || iBitArrayTest((uint32_t *)model, 15) || model[12] == 12) {
        simple = 1;
    }
    *(int32_t *)(edges + 72) = 0;
    for (i = 0; i < *(int32_t *)(edges + 5360); i++) {
        iFriendlyGobjGetEdge0(gobj, edges, edges + 1880 + i * 116, simple);
    }
    iFriendlyGobjPutUpFakeEdgePolys(gobj, edges, simple);
}