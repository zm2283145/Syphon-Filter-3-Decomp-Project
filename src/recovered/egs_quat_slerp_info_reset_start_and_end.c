#include "sf3/recovered.h"

/* EGSQuatSlerpInfoResetStartAndEnd: SYPHON.MAP name. Loads a new start/end quaternion pair into a slerp record
 * (q0 +0, q1 +16, angle +32, sin(angle) +36, flags +40, reference quaternion +44; 12-bit fixed point). The end is
 * negated to take the short way round - by the sign of q0.q1, or, when flag bit 1 is set, when q0 and q1 lie on
 * opposite sides of the reference quaternion. Flag bit 0 (true slerp) is set when the angle is not tiny
 * (dot < 4056) and its sine is non-zero. */
typedef struct { int32_t v[4]; } SfQuat;
typedef struct { SfQuat q0; SfQuat q1; int32_t ang; int32_t sn; int32_t flags; SfQuat ref; int32_t t; } SfSlerpInfo;
extern int32_t EGSMathArccos(int32_t c);

void EGSQuatSlerpInfoResetStartAndEnd(SfSlerpInfo *r, SfQuat *q0, SfQuat *q1)
{
    int32_t dot;
    int32_t d0;
    int32_t d1;
    uint8_t neg = 0;

    r->q0 = *q0;
    r->q1 = *q1;
    dot = (q0->v[0] * q1->v[0] + q0->v[1] * q1->v[1] + q0->v[2] * q1->v[2] + q0->v[3] * q1->v[3]) / 4096;
    if (r->flags & 2) {
        d0 = (q0->v[0] * r->ref.v[0] + q0->v[1] * r->ref.v[1] + q0->v[2] * r->ref.v[2] + q0->v[3] * r->ref.v[3]) / 4096;
        d1 = (q1->v[0] * r->ref.v[0] + q1->v[1] * r->ref.v[1] + q1->v[2] * r->ref.v[2] + q1->v[3] * r->ref.v[3]) / 4096;
        if ((d0 < 0 && d1 > 0) || (d0 > 0 && d1 < 0))
            neg = 1;
    } else if (dot < 0) {
        neg = 1;
    }
    if (neg) {
        dot = -dot;
        r->q1.v[0] = -r->q1.v[0];
        r->q1.v[1] = -r->q1.v[1];
        r->q1.v[2] = -r->q1.v[2];
        r->q1.v[3] = -r->q1.v[3];
    }
    if (dot < 4056) {
        r->ang = EGSMathArccos(dot);
        r->sn = rsin(r->ang);
        if (r->sn != 0) {
            r->flags |= 1;
            return;
        }
    }
    r->flags &= ~1;
}
