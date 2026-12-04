#include "sf3/recovered.h"

/* iFriendlyGetFuzzyDistancePoint2Point: SYPHON.MAP name by position (SF2 prototype 0x800B4134, same 612-byte size, after iFriendlyGobjGetEdge0). Approximate distance between two points: absolute axis deltas (abs), the largest moved first with a generic size/alignment-aware swap macro (inlined twice), result largest + (other two) / 4. */

/* iFriendlyGetFuzzyDistancePoint2Point (SYPHON.MAP name by position: SF2 prototype 0x800B4134, same size, after
 * iFriendlyGobjGetEdge0). Approximate distance between two points: sorts the absolute axis deltas so the largest
 * comes first (generic size/alignment-aware swap macro, inlined twice) and returns largest + (other two) / 4.
 * Local and macro names are authored. */

#define FRIENDLY_SWAP(x, y) { \
        uint8_t *pa_ = (uint8_t *)&(x); \
        uint8_t *pb_ = (uint8_t *)&(y); \
        uint32_t n_ = sizeof(x); \
        int32_t unit_; \
        uint32_t al_ = (uint32_t)pa_ | (uint32_t)pb_ | n_; \
        if (al_ & 1) unit_ = 1; \
        else if (al_ & 2) unit_ = 2; \
        else unit_ = 4; \
        n_ /= unit_; \
        while (n_-- != 0) { \
            switch (unit_) { \
            case 4: { uint32_t t_ = *(uint32_t *)pa_; *(uint32_t *)pa_ = *(uint32_t *)pb_; *(uint32_t *)pb_ = t_; } break; \
            case 2: { uint16_t t_ = *(uint16_t *)pa_; *(uint16_t *)pa_ = *(uint16_t *)pb_; *(uint16_t *)pb_ = t_; } break; \
            case 1: { uint8_t t_ = *pa_; *pa_ = *pb_; *pb_ = t_; } break; \
            } \
            pa_ += unit_; \
            pb_ += unit_; \
        } \
    }

int32_t iFriendlyGetFuzzyDistancePoint2Point(int32_t *p0, int32_t *p1)
{
    int32_t d[3];
    int32_t a[3];

    d[0] = p0[0] - p1[0];
    d[1] = p0[1] - p1[1];
    a[0] = __builtin_abs(d[0]);
    d[2] = p0[2] - p1[2];
    a[1] = __builtin_abs(d[1]);
    a[2] = __builtin_abs(d[2]);
    if (a[0] < a[1]) FRIENDLY_SWAP(a[0], a[1]);
    if (a[0] < a[2]) FRIENDLY_SWAP(a[0], a[2]);
    return a[0] + ((a[1] + a[2]) >> 2);
}

