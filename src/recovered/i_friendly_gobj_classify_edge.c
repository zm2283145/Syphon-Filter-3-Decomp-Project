#include "sf3/recovered.h"

/* iFriendlyGobjClassifyEdge: SYPHON.MAP name (SF2 claude/sf2-match-main 7458bee twin, sf2_claude_main_r25.c, opcode
 * shape identical, unchanged; claude match-main round 10). Sorts one friendly-AI edge into the six 25-entry edge lists
 * of the context (+0x48, 296-byte lists) by its screen-space span (edge y +4/+20 relative to ctx +0x728, scroll ctx
 * +0x718) and its two flag bits at +0x45 (tagged bit array) / +0x44 bit 2; each accepted edge stores the span midpoint
 * at +0x40. Bit test and list-room check are file-scope static inline helpers. */
static inline int32_t sfEdgeBitTest(void *ptr, int32_t index) { uint32_t *bits = (uint32_t *)ptr; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = 1 << (index & 0x1f); return (bits[word] & mask) != 0; } static inline uint8_t sfEdgeListRoom(void *list) { if (*(int32_t *)list < 25) return 1; return 0; } void iFriendlyGobjClassifyEdge(uint8_t *gobj, uint8_t *ctx, uint8_t *edge)
{
    typedef struct { int32_t n; uint8_t *e[73]; } SfEdgeList;
    typedef struct { uint8_t pad[72]; SfEdgeList lists[6]; } SfEdgeCtx;
#define EDGE_ADD(k) \
    if (sfEdgeListRoom(&((SfEdgeCtx *)ctx)->lists[k])) { \
        ((SfEdgeCtx *)ctx)->lists[k].e[((SfEdgeCtx *)ctx)->lists[k].n++] = edge; \
        *(int16_t *)(edge + 64) = mid; \
    }
    int32_t a = *(int32_t *)(edge + 4);
    int32_t b = *(int32_t *)(edge + 20);
    int32_t mid = (a + b) / 2 - *(int32_t *)(ctx + 1832);
    int32_t lo;
    int32_t s;

    if (a < b) {
        lo = a - *(int32_t *)(ctx + 1832);
        a = b - *(int32_t *)(ctx + 1832);
    } else {
        lo = b - *(int32_t *)(ctx + 1832);
        a = a - *(int32_t *)(ctx + 1832);
    }
    s = *(int32_t *)(ctx + 1816);
    if ((s >= 0 && a >= 168 && lo <= s + 251) ||
        (s <= 0 && a >= *(int32_t *)(ctx + 1816) + 168 && lo < 252)) {
        EDGE_ADD(3)
        if (sfEdgeBitTest(edge + 69, 0) && !(*(int32_t *)(edge + 68) & 4))
            EDGE_ADD(4)
    }
    if (a >= -48 && lo < 33) {
        if (sfEdgeBitTest(edge + 69, 1))
            EDGE_ADD(0)
        EDGE_ADD(1)
    }
    if (sfEdgeBitTest(edge + 69, 0) && !(*(int32_t *)(edge + 68) & 4) && a >= 64 && lo < 201)
        EDGE_ADD(2)
    if (!(*(int32_t *)(edge + 68) & 4) && a >= 219 && lo < 417)
        EDGE_ADD(5)
#undef EDGE_ADD
}
