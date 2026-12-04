#include "sf3/recovered.h"

/* iCollisionGobjGetFaceBelow (SYPHON.MAP name by position: SF2 prototype 0x800A3D18, same 904-byte size and the
 * EGSGeometryINT_PointProjectOnFacePlaneAlongY call). Finds the walkable face under a gobj: takes the collision
 * position plus the detector offset (raised by the detector height), walks the gobj's face list and, for each
 * face facing up (normal y >= 2048) with a vertex no more than 83 above the point and whose XZ outline contains the
 * point, projects the point on the face plane; keeps the closest face whose plane lies at most 83 above. Returns 1
 * when one was found (face, plane height and distance through the out pointers) and stores the height at
 * coll+0x106. Local and helper names are authored. */

typedef struct { int32_t vx, vy, vz, pad; } SfBelowVector;
typedef struct { int32_t count; SfBelowVector v[5]; } SfBelowPoly;

extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfBelowVector *point, SfBelowPoly *poly, int32_t *y);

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

static inline uint8_t iFaceHasVertexBelow(int16_t **verts, int32_t count, int32_t limit)
{
    uint8_t below = 0;

    if (verts[0][1] <= limit || verts[1][1] <= limit || verts[2][1] <= limit || (count == 4 && verts[3][1] <= limit))
        below = 1;
    return below;
}

static inline uint8_t iPointInPolyXZ(SfBelowVector *p, SfBelowPoly *poly)
{
    uint32_t result;
    SfBelowVector *v = poly->v;
    int32_t i;
    int32_t next;
    int32_t n = poly->count;

    for (i = 0; i < n; i++) {
        int32_t ax, az;

        next = i + 1;
        if (next == n)
            next = 0;
        ax = v[i].vx;
        az = v[i].vz;
        if ((az - v[next].vz) * (p->vx - ax) + (v[next].vx - ax) * (p->vz - az) > 0) {
            result = 0;
            goto done;
        }
    }
    result = 1;
done:
#ifdef SF_PS1_MATCHING
    /* Keep the polygon test result live separately from its byte mask. */
    __asm__("" : "=&r"(result) : "0"(result) : "$2");
#endif
    return result;
}

int32_t iCollisionGobjGetFaceBelow(uint8_t *gobj, uint8_t **faceOut, int32_t *yOut, int32_t *distOut)
{
    SfBelowVector pos;
    SfBelowPoly poly;
    int32_t y;
    uint8_t *coll;
    uint8_t *det;
    uint8_t *node;
    int32_t limit;
    int32_t found;
    int32_t i;
    int32_t d;
    SfBelowVector *pv;

    coll = *(uint8_t **)(gobj + 0xC);
    det = *(uint8_t **)(*(uint8_t **)(coll + 0x160) + 0x128);
    pos = *(SfBelowVector *)coll;
    pos.vx += *(int32_t *)(det + 0x30);
    pos.vy += *(int32_t *)(det + 0x34);
    found = 0;
    pos.vz += *(int32_t *)(det + 0x38);
    pos.vy -= *(int16_t *)(det + 0x14);
    *faceOut = 0;
    *distOut = 0x7FFFFFFF;
    *yOut = -32767;
    node = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x28);
    limit = pos.vy + 83;
    while (node) {
        uint8_t *face = node + 8;
        int32_t count = *(int32_t *)(node + 0x1C);
        int16_t **verts = (int16_t **)(node + 0x20);

        pv = poly.v;
        if (!(iBitArrayTest((uint32_t *)(node + 0x1A), 0) && (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2)) &&
            (*(int16_t **)(node + 0x10))[1] >= 2048 && iFaceHasVertexBelow(verts, count, limit)) {
            poly.count = count;
            for (i = 0; i < poly.count; i++) {
                pv[i].vx = verts[i][0];
                pv[i].vy = verts[i][1];
                pv[i].vz = verts[i][2];
            }
            if (iPointInPolyXZ(&pos, &poly)) {
                uint8_t ok = EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos, &poly, &y);

                d = pos.vy - y;
                if (ok && d >= -83 && d < *distOut) {
                    *faceOut = face;
                    found = 1;
                    *yOut = y;
                    *distOut = d;
                }
            }
        }
        node = *(uint8_t **)(node + 4);
    }
    *(int16_t *)(*(uint8_t **)(gobj + 0xC) + 0x106) = *yOut;
    return found;
}
