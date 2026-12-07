#include "sf3/recovered.h"

/* sf3_rotation_ease_update 0x80037B98 (1020 bytes + 4-byte pad): no SF2/SF1 name; fresh C from the SF3
 * disassembly (copilot round 10). Its only caller is 0x80038648. Eases a 12-bit Euler rotation block at
 * owner+0x1330: steps the goal toward the destination over `steps` frames (wrapping each axis to
 * [-0x800, 0x800]), computes the clamped acceleration toward the goal (which retail leaves unused), then
 * builds a YXZ rotation from the current angles and applies it to the two attached frames at owner+0x1320.
 * Keys: sfWrapSub/sfClamp store through an out pointer, and sfVecStep scales the vector through a pointer
 * parameter (the first element's store is then a non-struct MEM, which retail schedules into the next
 * call's delay slot); sfRot is the same YXZ setup inline as iGameCameraUpdateTargetBasePosition. Field
 * names are guesses. */

typedef struct SfCrVec { int32_t x, y, z, pad; } SfCrVec;
typedef struct SfCrMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfCrMatrix;
typedef struct SfCrRot {
    SfCrVec cur;     /* 0x1330 */
    SfCrVec vel;     /* 0x1340 */
    SfCrVec goal;    /* 0x1350 */
    SfCrVec dest;    /* 0x1360 */
    int32_t steps;   /* 0x1370 */
    int32_t lim;     /* 0x1374 */
    int32_t scale;   /* 0x1378 */
} SfCrRot;
typedef struct SfCrObj { uint8_t pad_0[12]; void *frame; } SfCrObj;
typedef struct SfCrCam { uint8_t pad_0[0x1320]; SfCrObj *obj[2]; uint8_t pad_1328[8]; SfCrRot rot; } SfCrCam;

extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
extern void RotMatrixYXZ();
extern void EGSFrameSetRotationMatrix(void *frame, int32_t a, SfCrMatrix *m);

static inline void sfRot(int32_t *rr, int16_t *mm)
{
    struct { int16_t x, y, z, pad; } sv, t;
    memset(&t, 0, 8);
    t.x = rr[0];
    t.y = rr[1];
    t.z = rr[2];
    sv = t;
    RotMatrixYXZ(&sv, mm);
}

static inline void sfWrapSub(int32_t *out, int32_t from, int32_t to)
{
    *out = (to - from) & 0xFFF;
    if (*out > 0x800) *out -= 0x1000;
}

static inline void sfVecStep(int32_t *v, SfCrRot *r)
{
    v[0] = EGSMathFIXMul(v[0], EGSMathFIXDiv(1, r->steps));
    v[1] = EGSMathFIXMul(v[1], EGSMathFIXDiv(1, r->steps));
    v[2] = EGSMathFIXMul(v[2], EGSMathFIXDiv(1, r->steps));
}

static inline void sfClamp(int32_t *out, int32_t v, int32_t lim)
{
    if (v > lim) *out = lim;
    else if (v < -lim) *out = -lim;
    else *out = v;
}

void sf3_rotation_ease_update(SfCrCam *cam)
{
    SfCrRot *r = &cam->rot;
    int32_t d[4];
    int32_t a[4];
    int32_t s[4];
    SfCrMatrix m;
    int32_t i;

    if (r->lim == 0 || r->scale == 0)
        return;
    if (r->steps != 0) {
        if (r->steps == 1) {
            r->goal = r->dest;
        } else {
            sfWrapSub(&s[0], r->goal.x, r->dest.x);
            sfWrapSub(&s[1], r->goal.y, r->dest.y);
            sfWrapSub(&s[2], r->goal.z, r->dest.z);
            sfVecStep(s, r);
            r->goal.x = (r->goal.x + s[0]) & 0xFFF;
            if (r->goal.x > 0x800) r->goal.x -= 0x1000;
            r->goal.y = (r->goal.y + s[1]) & 0xFFF;
            if (r->goal.y > 0x800) r->goal.y -= 0x1000;
            r->goal.z = (r->goal.z + s[2]) & 0xFFF;
            if (r->goal.z > 0x800) r->goal.z -= 0x1000;
        }
    }
    sfWrapSub(&d[0], r->cur.x, r->goal.x);
    sfWrapSub(&d[1], r->cur.y, r->goal.y);
    sfWrapSub(&d[2], r->cur.z, r->goal.z);
    d[0] *= r->scale;
    d[1] *= r->scale;
    d[2] *= r->scale;
    a[0] = d[0] - r->vel.x;
    a[1] = d[1] - r->vel.y;
    a[2] = d[2] - r->vel.z;
    sfClamp(&a[0], a[0], r->lim);
    sfClamp(&a[1], a[1], r->lim);
    sfClamp(&a[2], a[2], r->lim);
    if (r->steps > 0)
        r->steps--;
    sfRot(&r->cur.x, &m.m[0][0]);
    for (i = 0; i < 2; i++) {
        if (cam->obj[i] != 0)
            EGSFrameSetRotationMatrix(cam->obj[i]->frame, 0, &m);
    }
}
