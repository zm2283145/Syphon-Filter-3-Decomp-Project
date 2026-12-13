#include "sf3/recovered.h"

/* iGameCameraUpdateTargetBasePosition 0x80034ABC (916 bytes + 12-byte pad): SF2 prototype SYPHON.MAP name.
 * Fresh C from the SF3 disassembly (copilot round 9). Builds the target camera base position from the
 * followed gobj's position and its YXZ-rotated forward axis. Keys: sfRot/sfAxis are static inline helpers
 * (retail inlines the RotMatrixYXZ setup and axis extraction); field names are guesses. */
static inline void sfRot(int32_t *rr, int16_t *mm)
{
    struct { int16_t x, y, z, pad; } sv, t;
    extern void RotMatrixYXZ();
    memset(&t, 0, 8);
    t.x = rr[0];
    t.y = rr[1];
    t.z = rr[2];
    sv = t;
    RotMatrixYXZ(&sv, mm);
}

static inline void sfAxis(int32_t *rr, int32_t *out)
{
    struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } m;
    sfRot(rr, &m.m[0][0]);
    out[0] = m.m[0][2];
    out[1] = m.m[1][2];
    out[2] = m.m[2][2];
}

void iGameCameraUpdateTargetBasePosition(uint8_t *cam)
{
    typedef struct SfGcVec { int32_t x, y, z, pad; } SfGcVec;
    typedef struct SfGcMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGcMatrix;
    extern SfGcVec D_8010C114;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void EGSMath_VectorModulus(SfGcVec *v, int32_t *len);
    extern void sfNormal(SfGcVec *in, SfGcVec *out) __asm__("GTEMath_VectorNormal");
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    SfGcVec base;
    SfGcVec rot;
    SfGcVec axis;
    SfGcVec off;
    SfGcVec res;
    SfGcVec up = D_8010C114;
    uint8_t *gobj;
    int32_t zoom;

    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 2272) == 0) {
        rot.x = *(int32_t *)(gobj + 2280);
    } else {
        rot = *(SfGcVec *)(gobj + 2280);
    }
    sfAxis(&rot.x, &axis.x);
    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 1948) == 0) {
        zoom = *(int32_t *)(gobj + 1956);
    } else {
        *(SfGcVec *)&zoom = *(SfGcVec *)(gobj + 1956);
    }
    off.x = EGSMathFIXMul(axis.x, zoom);
    off.y = EGSMathFIXMul(axis.y, zoom);
    off.z = EGSMathFIXMul(axis.z, zoom);
    base = *(SfGcVec *)(*(uint8_t **)(cam + 156) + 4);
    base.x += *(int32_t *)(cam + 0x129c);
    base.y += *(int32_t *)(cam + 0x12a0);
    base.z += *(int32_t *)(cam + 0x12a4);
    res.x = base.x - off.x;
    res.y = base.y - off.y;
    res.z = base.z - off.z;
    if (*(int32_t *)(cam + 0x134) == 1) {
        SfGcVec tgt;
        SfGcVec diff;
        int32_t len;
        gobj = *(uint8_t **)(cam + 164);
        if (*(int32_t *)(gobj + 328) == 0) {
            tgt.x = *(int32_t *)(gobj + 384);
        } else {
            tgt = *(SfGcVec *)(gobj + 384);
        }
        diff.x = tgt.x - res.x;
        diff.y = tgt.y - res.y;
        diff.z = tgt.z - res.z;
        EGSMath_VectorModulus(&diff, &len);
        if (len > 16) {
            sfNormal(&diff, &diff);
            diff.x = EGSMathFIXMul(diff.x, 16);
            diff.y = EGSMathFIXMul(diff.y, 16);
            diff.z = EGSMathFIXMul(diff.z, 16);
            res.x += diff.x;
            res.y += diff.y;
            res.z += diff.z;
        } else {
            res = tgt;
        }
    }
    up.x = 1;
    up.y = 1;
    up.z = 1;
    *(SfGcVec *)(cam + 176) = res;
    *(SfGcVec *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 324, cam + 168);
}