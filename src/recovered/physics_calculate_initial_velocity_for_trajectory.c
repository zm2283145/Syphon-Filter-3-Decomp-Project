#include "sf3/recovered.h"

/* SF3 MAIN 0x80041190 (1152 bytes). PhysicsCalculateInitialVelocityForTrajectory: SF2 prototype SYPHON.MAP name
 * (SF2 0x8003F00C, same 0x480 size, just before WeaponDetermineGrenadeInitialVelocity, its caller here too).
 * Solves the launch velocity that carries a projectile from `from` to `to` under gravity 10518 (1/4096 units):
 * straight up when there is no horizontal distance, flat when the clamped elevation is zero, otherwise from the
 * tangent of the elevation angle. Fresh C from the disassembly; no SF1/SF2 source exists. Keys: MAX/MIN are the
 * GNU statement-expression forms (typeof temporaries), which give retail's compare direction and single MIN
 * evaluation; POS_PART is the branch-free v & -(v > 0) of collision_set_up_box.c; ang[2] is one memory-resident
 * pair (its address goes to the XZ-plane angle helper), so every ang[1] step stores; the FIXMul/sqrt chain is written
 * in both arms and gcc cross-jumps it, which leaves the stores in call delay slots and the r.y reload after the join.
 * The speed temporary t carries one documented register-variable hint ($3 / v1, emits no instructions): without it
 * global allocation inherits the speed parameter's a2 preference (7-instruction register-only diff); every other
 * spelling tried (in-place speed, ternary, reused negated angle) either keeps a2 or swaps s0/s1. Assembled with
 * maspsx --expand-div (retail divide trap checks), an existing authenticated setting. Field names are guesses.
 * Whole function rebuilds byte-exact. */

#define MAX(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a > _b ? _a : _b; })
#define POS_PART(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
#define MIN(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a < _b ? _a : _b; })

typedef struct { int32_t x, y, z, pad; } SfTrjVec;

void PhysicsCalculateInitialVelocityForTrajectory(SfTrjVec *from, SfTrjVec *to, int32_t speed, int32_t maxAngle,
                                                   SfTrjVec *out)
{
    extern void EGSMath_VectorModulus(SfTrjVec *v, int32_t *len);
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(SfTrjVec *v, int32_t *angle);
    extern int32_t SquareRoot12(int32_t v);
    extern int32_t rsin(int32_t a);
    extern int32_t rcos(int32_t a);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    SfTrjVec d;
    SfTrjVec p;
    SfTrjVec r;
    SfTrjVec n;
    SfTrjVec h;
    int32_t ang[2];
    int32_t tan;
    int32_t den;
    register int32_t t __asm__("$3");

    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    h = d;
    h.y = 0;
    EGSMath_VectorModulus(&h, &p.x);
    p.z = 0;
    p.y = d.y;
    if (p.x == 0) {
        r.x = 0;
        if (p.y > 0)
            r.y = SquareRoot12(p.y * 21036);
        else
            r.y = 0;
    } else {
        EGSGeometryINT_VectorGetAngleFromXZPlane(&d, &ang[0]);
        ang[0] = -ang[0];
        if (ang[0] > 0)
            t = speed * (0x400 - ang[0]) / 4096;
        else
            t = speed / 4;
        speed = POS_PART(t);
        ang[0] += POS_PART(speed);
        ang[0] = MAX(maxAngle, ang[0]);
        ang[0] = MAX(-0x3FF, MIN(0x3FF, ang[0]));
        if (ang[0] == 0) {
            r.y = 0;
            if (p.x * p.x <= 0x31D8C)
                r.x = SquareRoot12(p.x * -(p.x * 10518) / (p.y * 2));
            else
                r.x = SquareRoot12(-(p.x * 10518) / (p.y * 2) * p.x);
        } else {
            tan = EGSMathFIXDiv(rsin(ang[0]), rcos(ang[0]));
            den = ((p.y << 12) - p.x * tan) * 2;
            if (den >= 0)
                den = -1;
            if (p.x * p.x <= 0x31D8C) {
                ang[1] = p.x * -(p.x * 10518);
                ang[1] = EGSMathFIXDiv(ang[1], den);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                r.y = SquareRoot12(ang[1]);
            } else {
                ang[1] = -(p.x * 10518);
                ang[1] = EGSMathFIXDiv(ang[1], den);
                ang[1] = ang[1] * p.x;
                ang[1] = EGSMathFIXMul(ang[1], tan);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                r.y = SquareRoot12(ang[1]);
            }
            if (tan < 0)
                r.y = -r.y;
            r.x = EGSMathFIXDiv(r.y, tan);
        }
    }
    n = d;
    n.y = 0;
    GTEMath_VectorNormal((uint32_t *)&n, (uint32_t *)&n);
    out->x = EGSMathFIXMul(n.x, r.x);
    out->y = EGSMathFIXMul(n.y, r.x);
    out->z = EGSMathFIXMul(n.z, r.x);
    out->y = r.y;
}
