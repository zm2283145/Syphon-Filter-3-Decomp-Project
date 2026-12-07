#include "sf3/recovered.h"

/* SF3 MAIN 0x80093E54 (1308 bytes). iCollisionGobjUpdateRotation: SF2 prototype SYPHON.MAP name
 * (SF2 0x8008CA74). Fresh C from the SF3 disassembly; no SF1/SF2 source exists.
 * Note: the nested auto inline helper iPositive (the SF1 nested-helper technique) is passed isNine as its
 * lower bound. On that path isNine is always 0, so the helper is exactly v > 0 ? v : 0. Retail compares against
 * the register holding isNine rather than $zero, and only this spelling reproduces that, so treat it as a
 * documented register-steering construct. Whole function rebuilds byte-exact against SF3 retail; copilot
 * sweep round 16. */

void iCollisionGobjUpdateRotation(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern const Vec mCollisionDetectorOffset;
    extern void PhysicsGobjTriggerRotation(uint8_t *gobj, int32_t *a, int32_t *b, int32_t scale);
    Vec vec;
    Vec move;
    Vec dir;
    Mat m;
    uint8_t *cw;
    int32_t k;
    int32_t t;
    int32_t scale;
    uint8_t type;
    uint8_t isSeven;
    uint8_t isNine;

    auto inline int32_t iPositive(int32_t v, int32_t lo) { return v > lo ? v : 0; }

    type = gobj[38];
    if (type == 1 || type == 2) {
        vec = *(Vec *)(*(uint8_t **)(gobj + 12) + 0xA0);
        vec.x = 0;
        vec.z = 0;
        vec.y = -vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += vec.x;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += vec.z;
        return;
    }
    cw = *(uint8_t **)(gobj + 12);
    if (!(*(int32_t *)(cw + 0x154) & 2))
        return;
    isSeven = type == 7;
    isNine = type == 9;
    if (!isSeven) {
        if (!isNine) {
            vec.x = *(int32_t *)(cw + 0xE0) + *(int32_t *)(cw + 0xF0);
            vec.y = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE4) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4);
            vec.z = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE8) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8);
            move = vec;
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11E);
            if (k != 0x1000) {
                if (k != 0) {
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x = 0;
                    move.y = 0;
                    move.z = 0;
                }
            }
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11C);
            if (k != 0) {
                if (k != 0x1000) {
                    k += 0x1000;
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x *= 2;
                    move.y *= 2;
                    move.z *= 2;
                }
            }
            move.x = -move.x;
            move.y = -move.y;
            move.z = -move.z;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += move.x;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += move.y;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += move.z;
        }
    } else if (!isNine) {
        int16_t *src = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
        dir = mCollisionDetectorOffset;
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][0];
        vec.y = m.m[1][0];
        vec.z = m.m[2][0];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x23D;
        if (vec.y >= 0xFA) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x23D, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][2];
        vec.y = m.m[1][2];
        vec.z = m.m[2][2];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x28F;
        if (vec.y >= 0xB3) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x28F, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        PhysicsGobjDampenRotation(gobj, 0x399);
    }
}
