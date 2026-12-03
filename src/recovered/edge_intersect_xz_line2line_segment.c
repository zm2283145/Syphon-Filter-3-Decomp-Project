#include "sf3/recovered.h"

/* iEdgeINT_IsIntersectXZLine2LineSegment: name from the SF2 prototype SYPHON.MAP (neighbour after iEdgeIsIntersectXYPointToFace, segment variant of iEdgeINT_IsIntersectXZLine2Line); callees from the same MAP. */

/* iEdgeINT_IsIntersectXZLine2LineSegment: name from the SF2 prototype SYPHON.MAP (neighbour after
   iEdgeIsIntersectXYPointToFace, same as iEdgeINT_IsIntersectXZLine2Line but the hit requires the
   crossing to lie on segment b). XZ-plane intersection of line a with segment b (point at +0,
   direction at +0x10); optionally returns the Y on b and the intersection point. */
typedef struct SfEdgeLine {
    int32_t x, y, z, pad;
    int32_t dx, dy, dz, pad2;
} SfEdgeLine;

extern int32_t EGSMathFIXDiv(int32_t numerator, int32_t denominator);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);

static inline void iEdgeXZCross(SfEdgeLine *a, SfEdgeLine *b, int32_t *num, int32_t *den)
{
    int32_t ndx = -a->dx;
    int32_t ndz = -a->dz;
    int32_t p1 = ndx * b->dz;
    int32_t p2 = ndz * b->dx;
    int32_t p3 = (a->z - b->z) * ndx;
    int32_t p4 = (a->x - b->x) * ndz;

    *den = p1 - p2;
    *num = p3 - p4;
}

static inline void iEdgeXZFraction(int32_t *t, int32_t num, int32_t den)
{
    *t = EGSMathFIXDiv(num, den);
}

void iEdgeINT_IsIntersectXZLine2LineSegment(SfEdgeLine *a, SfEdgeLine *b, uint8_t *intersects, int32_t *y, int32_t *point)
{
    int32_t num;
    int32_t den;
    int32_t t;

    iEdgeXZCross(a, b, &num, &den);
    if (den > 0) {
        *intersects = num >= 0 && num <= den;
    } else if (den < 0) {
        *intersects = num <= 0 && num >= den;
    } else {
        *intersects = 0;
    }
    if (*intersects) {
        if (y || point)
            iEdgeXZFraction(&t, num, den);
        if (y) {
            *y = EGSMathFIXMul(b->dy, t);
            *y += b->y;
        }
        if (point) {
            point[0] = EGSMathFIXMul(b->dx, t);
            point[1] = b->dy;
            point[2] = EGSMathFIXMul(b->dz, t);
            point[0] += b->x;
            point[2] += b->z;
        }
    }
}