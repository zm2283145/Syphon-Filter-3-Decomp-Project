#include "sf2/recovered.h"

/* SF3 retail 0x80093330, 1080 bytes. Ported from SF2's round-39 callback
 * at 0x80090AEC with the existing SF3 edge-intersection inline helpers.
 * Finds the grab point on the updated grab edge by
 * intersecting the hand position with the edge in XZ, offsets it along the edge
 * normal and its perpendicular, then stores the point and the hand position in
 * the grab record (and in the parent frame's space when one is attached).
 * The XZ intersection helper is the SF3 iEdgeINT_IsIntersectXZLine2Line form,
 * inlined as in retail. Types describe the accessed fields. */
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


typedef struct SfGeVec {
    int32_t x, y, z, pad;
} SfGeVec;

static inline int iGeIsZero(int32_t *v)
{
    return v[0] == 0 && v[1] == 0 && v[2] == 0;
}

static inline void iGeIntersect(SfEdgeLine *a, SfEdgeLine *b, uint8_t *intersects,
                               int32_t *y, SfGeVec *point)
{
    int32_t num;
    int32_t den;
    int32_t t;

    iEdgeXZCross(a, b, &num, &den);
    if (den != 0)
        *intersects = 1;
    else
        *intersects = 0;
    if (*intersects) {
        if (y || point)
            iEdgeXZFraction(&t, num, den);
        if (y) {
            *y = EGSMathFIXMul(b->dy, t);
            *y += b->y;
        }
        if (point) {
            ((int32_t *)point)[0] = EGSMathFIXMul(b->dx, t);
            point->y = b->dy;
            point->z = EGSMathFIXMul(b->dz, t);
            point->x += b->x;
            point->z += b->z;
        }
    }
}

typedef struct SfGeK {
    int32_t v;
} SfGeK;

static inline void iGeScale(int32_t *out, SfGeVec *in, SfGeK *k)
{
    out[0] = EGSMathFIXMul(in->x, k->v);
    out[1] = EGSMathFIXMul(in->y, k->v);
    out[2] = EGSMathFIXMul(in->z, k->v);
}

void iCollisionGobjGrabEdgeInitCallback(uint8_t *gobj, uint8_t *grab)
{
    extern SfEdgeLine *EdgeGobjGetUpdatedGrabEdge(uint8_t *);
    SfGeVec pos;
    SfEdgeLine line;
    SfGeVec pt;
    uint8_t hit;
    int32_t y;
    SfEdgeLine *edge;
    uint8_t *frame;
    int32_t *p;

    if (grab == 0 || gobj == 0 || *(int32_t *)(gobj + 0xc) == 0)
        return;
    edge = EdgeGobjGetUpdatedGrabEdge(gobj);
    if (!(*(uint32_t *)(grab + 0x7c) & 1))
        return;
    if (*(uint32_t *)(grab + 0x30) & 1)
        return;
    frame = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[*(int8_t *)(grab + 0x31)];
    if (iGeIsZero((int32_t *)(grab + 4)) == 1) {
        pos.x = *(int32_t *)(frame + 0x14);
        pos.y = *(int32_t *)(frame + 0x18);
        pos.z = *(int32_t *)(frame + 0x1c);
        pos.y = -pos.y;
    } else {
        EGSFrameTransformPoint((uint32_t *)(grab + 4), (SfFrame *)frame, 0, (uint32_t *)&pos);
    }
    *(SfGeVec *)&line.x = pos;
    *(SfGeVec *)&line.dx = *(SfGeVec *)((uint8_t *)edge + 0x20);
    iGeIntersect(&line, edge, &hit, &y, &pt);
    pt.y = y;
    if (hit) {
        pt.y += *(int32_t *)(grab + 0x70);
        if (*(int32_t *)(grab + 0x6c) != 0 || *(int32_t *)(grab + 0x74) != 0) {
            SfGeVec v;
            SfGeVec scaled;

            v = *(SfGeVec *)((uint8_t *)edge + 0x10);
            v.y = 0;
            GTEMath_VectorNormal((uint32_t *)&v, (uint32_t *)&v);
            iGeScale((int32_t *)&scaled, &v, (SfGeK *)(grab + 0x6c));

            pt.x += scaled.x;
            pt.y += scaled.y;
            pt.z += scaled.z;
            if (*(int32_t *)(grab + 0x74) != 0) {
                SfGeVec perp;
                SfGeVec scaled2;

                perp.x = -v.z;
                perp.y = 0;
                perp.z = v.x;
                iGeScale((int32_t *)&scaled2, &perp, (SfGeK *)(grab + 0x74));

                pt.x += scaled2.x;
                pt.y += scaled2.y;
                pt.z += scaled2.z;
            }
        }
        *(SfGeVec *)(grab + 0x20) = pt;
        *(uint32_t *)(grab + 0x30) |= 1;
        p = (int32_t *)(grab + 0x34);
        p[0] = *(int32_t *)(frame + 0x14);
        p[1] = *(int32_t *)(frame + 0x18);
        p[2] = *(int32_t *)(frame + 0x1c);
        p[1] = -p[1];
        if (*(int32_t *)(grab + 0x44) != 0) {
            EGSFrameTransformPoint((uint32_t *)(grab + 0x20), 0, *(SfFrame **)(grab + 0x44), (uint32_t *)(grab + 0x4c));
            EGSFrameTransformPoint((uint32_t *)(grab + 0x34), 0, *(SfFrame **)(grab + 0x44), (uint32_t *)(grab + 0x5c));
        }
    }
}

