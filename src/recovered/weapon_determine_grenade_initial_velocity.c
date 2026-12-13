#include "sf3/recovered.h"

/* SF3 MAIN 0x80041688 (840 bytes). WeaponDetermineGrenadeInitialVelocity: SF2 prototype SYPHON.MAP name.
 * Computes the throw velocity of a grenade from the thrower's facing (or the target position when one is held),
 * via the trajectory helper at 0x80041190, with a random spread. Fresh C from the disassembly. Keys: the
 * EGSGeometry_AngleToVectorYX helper is a static inline (memset SVECTOR, copy, RotMatrixYXZ, m[2]/m[5]/m[8]) as in
 * egs_geometry_angle_to_vector_yx.c; the forward-vector stores are written in both OBJ_FLAG arms and gcc
 * cross-jumps them into one shared tail, which gives retail's stack reload; OBJ_FLAG is the macro of
 * target_calc_prob.c. Assembled with maspsx --expand-div (retail divide trap checks), an existing authenticated
 * setting. Field names are guesses. Whole function rebuilds byte-exact. */

#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })

typedef struct { int32_t x, y, z, pad; } SfGrnVec;
typedef struct { int16_t x, y, z, pad; } SfGrnSVec;

static inline void sfAngleToVectorYX(SfGrnVec *angles, SfGrnVec *vector)
{
    extern void RotMatrixYXZ(SfGrnSVec *r, int16_t *m);
    int16_t matrix[16];
    SfGrnSVec copy;
    SfGrnSVec rotation;

    memset(&rotation, 0, 8);
    rotation.x = angles->x;
    rotation.y = angles->y;
    rotation.z = angles->z;
    copy = rotation;
    RotMatrixYXZ(&copy, matrix);
    vector->x = matrix[2];
    vector->y = matrix[5];
    vector->z = matrix[8];
}

void WeaponDetermineGrenadeInitialVelocity(uint8_t *gobj, uint8_t *target, int32_t speed, int32_t spread,
                                           SfGrnVec *targetPos, SfGrnVec *from, SfGrnVec *out)
{
    extern int32_t ratan2(int32_t y, int32_t x);
    extern void func_80041610(uint8_t *target, SfGrnVec *out);
    extern int rand(void);
    extern void sfTrajectory(SfGrnVec *from, SfGrnVec *to, int32_t speed, int32_t angle, SfGrnVec *out) __asm__("sf_func_80041190");
    SfGrnVec dir;
    SfGrnVec ang;
    SfGrnVec tpos;
    SfGrnVec base;

    if (target == 0 && targetPos == 0) {
        int16_t *m;
        int32_t scale;

        if (OBJ_FLAG(gobj, 25)) {
            m = ***(int16_t ****)(*(uint8_t **)(gobj + 0x20) + 0xF8);
            dir.x = m[2];
            dir.y = m[5];
            dir.z = m[8];
            dir.y = -dir.y;
        } else {
            m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 0xC);
            dir.x = m[2];
            dir.y = m[5];
            dir.z = m[8];
            dir.y = -dir.y;
        }
        if (dir.y != 0) {
            dir.y = 0;
            GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        }
        ang.y = ratan2(dir.x, dir.z);
        speed /= 4;
        ang.x = -speed;
        ang.z = 0;
        sfAngleToVectorYX(&ang, &dir);
        scale = speed * 96 + 0x38000;
        out->x = EGSMathFIXMul(dir.x, scale);
        out->y = EGSMathFIXMul(dir.y, scale);
        out->z = EGSMathFIXMul(dir.z, scale);
        base = *(SfGrnVec *)(*(uint8_t **)(gobj + 0xC) + 0x20);
        out->x += base.x;
        out->y += base.y;
        out->z += base.z;
    } else {
        if (targetPos != 0) {
            tpos.x = targetPos->x;
            tpos.y = targetPos->y;
            tpos.z = targetPos->z;
        } else {
            func_80041610(target, &tpos);
            if (spread != 0) {
                tpos.x += rand() % spread - (spread >> 1);
                tpos.z += rand() % spread - (spread >> 1);
            }
        }
        sfTrajectory(from, &tpos, speed, -0x400, out);
    }
}