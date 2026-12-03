#include "sf3/recovered.h"

/* iEdgeCheckYRange: name from the SF2 prototype SYPHON.MAP (same 396-byte size and single call to iEdgeINT_IsIntersectXZLine2Line as SF2 0x800B6B20); checks the edge height at the XZ intersection with the object's facing line against the range (optionally widened by the object height). */

/* Name from the SF2 prototype SYPHON.MAP (same 396-byte size as SF2 iEdgeCheckYRange, after
   iFriendlySolveForYOn2dLine). Intersects the object's facing line with the edge in XZ and checks the
   edge height at that point against the range. */
typedef struct SfEdgeVec4 {
    int32_t x, y, z, pad;
} SfEdgeVec4;

typedef struct SfEdgeLine {
    SfEdgeVec4 point;
    SfEdgeVec4 dir;
} SfEdgeLine;

typedef struct SfEdgeRange {
    uint8_t opaque_00[0x0c];
    int32_t low_0c;
    int32_t high_10;
    uint8_t opaque_14[0x14];
    uint32_t flags_28;
} SfEdgeRange;

extern void iEdgeINT_IsIntersectXZLine2Line(SfEdgeLine *a, SfEdgeLine *b, uint8_t *intersects, int32_t *y,
                                            int32_t *point);

int32_t iEdgeCheckYRange(uint8_t *edge, int32_t *offset, uint8_t *gobj, SfEdgeRange *range)
{
    SfEdgeLine facing;
    SfEdgeLine line;
    uint8_t hit;
    int32_t y;
    int32_t result = 1;
    int32_t dy;

    facing.point = *(SfEdgeVec4 *)(gobj + 0x724);
    facing.dir = *(SfEdgeVec4 *)(edge + 0x30);
    facing.point.x += offset[0];
    facing.point.y += offset[1];
    facing.point.z += offset[2];
    line.point = *(SfEdgeVec4 *)edge;
    line.dir = *(SfEdgeVec4 *)(edge + 0x20);
    iEdgeINT_IsIntersectXZLine2Line(&facing, &line, &hit, &y, 0);
    if (hit) {
        int32_t low, high, height;

        dy = y - *(int32_t *)(gobj + 0x728);
        low = range->low_0c;
        high = range->high_10;
        if (!(range->flags_28 & 1)) {
            if (dy < low || high < dy)
                result = 0;
        } else {
            height = *(int32_t *)(gobj + 0x718);
            if (dy < low + height || high < dy) {
                if (dy < low || high + height < dy)
                    result = 0;
            }
        }
    }
    return result;
}