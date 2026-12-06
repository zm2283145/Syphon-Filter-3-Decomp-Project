#include "sf3/recovered.h"

/* iMovementGobjLean: SYPHON.MAP prototype name (opcode shape 1.000). Leans a game object's collision body into its
 * motion: unless the object type (+0x10 -> byte +0xC) is 17, takes the body's velocity (+0x80, scaled by 4096) and,
 * for a type-1 object with tagged bit 3 set whose body is not flagged 0x80 (+0x154) and whose horizontal speed (+0x20,
 * modulus) passes a speed-dependent threshold, targets a forward lean from the body's current angle (+0xA0, y * -4
 * clamped to +-0xC16C1) minus the velocity, otherwise half the backward velocity; the X lean follows the X velocity;
 * the difference to the current angle (Y zeroed) is added to the angular velocity (+0xF0). Fresh C by claude match-
 * main round 10; the speed and angle records keep their scalar right after the vector, as retail's frame does. RETAIL
 * NOTE: the clamp ends in 'else r.lim = r.lim;' because retail stores the unclamped value twice: once before the
 * compares (0x8006DA54 sw v1,0x58(sp), branch delay slot) and again on the in-range path (0x8006DA7C sw v1,0x58(sp));
 * the conditional-expression form gives a different body (98 words). */

#include "sf3/script.h"

typedef struct SfLnVec { int32_t x, y, z, pad; } SfLnVec;
typedef struct SfLnAngle { SfLnVec a; int32_t lim; } SfLnAngle;
typedef struct SfLnSpeed { SfLnVec w; int32_t len; } SfLnSpeed;

extern SfLnVec D_8010D4BC;
extern void EGSMath_VectorModulus(SfLnVec *vector, int32_t *modulus);

#define COLL (*(uint8_t **)(gobj + 12))

void iMovementGobjLean(uint8_t *gobj)
{
    SfLnVec v;
    SfLnVec target;
    SfLnSpeed m;
    SfLnAngle r;
    SfLnVec d;

    target = D_8010D4BC;
    if ((*(uint8_t **)(gobj + 16))[12] == 17)
        return;
    v = *(SfLnVec *)(COLL + 128);
    v.x <<= 12;
    v.y <<= 12;
    v.z <<= 12;
    if (iBitArrayTest(3, *(uint32_t **)(gobj + 16)) && (*(uint8_t **)(gobj + 16))[12] == 1 &&
        !(*(uint32_t *)(COLL + 340) & 0x80)) {
        m.w = *(SfLnVec *)(COLL + 32);
        m.w.y = 0;
        EGSMath_VectorModulus(&m.w, &m.len);
        if (v.z > 0x4FA4F ? m.len >= 0x3321 : m.len > 0xB320) {
            r.a = *(SfLnVec *)(COLL + 160);
            r.lim = -r.a.y * 4;
            if (r.lim > 0xC16C1)
                r.lim = 0xC16C1;
            else if (r.lim < -0xC16C1)
                r.lim = -0xC16C1;
            else
                r.lim = r.lim;
            target.z = r.lim - v.z;
            target.z /= 8;
        } else {
            target.z = -(v.z / 2);
        }
    } else {
        target.z = -(v.z / 2);
    }
    r.a = *(SfLnVec *)(COLL + 160);
    target.x = -(v.x + r.a.x) / 2;
    d.x = target.x - r.a.x;
    d.y = target.y - r.a.y;
    d.z = target.z - r.a.z;
    d.y = 0;
    *(int32_t *)(COLL + 240) += d.x;
    *(int32_t *)(COLL + 244) += d.y;
    *(int32_t *)(COLL + 248) += d.z;
}
