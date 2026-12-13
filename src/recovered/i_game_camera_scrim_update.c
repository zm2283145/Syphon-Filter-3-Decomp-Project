#include "sf3/recovered.h"

typedef struct SfGsVec { int32_t vx, vy, vz, pad; } SfGsVec;
typedef struct SfGsMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGsMatrix;

static inline void sfRot(int32_t *rr, SfGsMatrix *mm)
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

#define SF_GS_MAX(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a > _b ? _a : _b; })
#define SF_GS_POS(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
extern int32_t D_80122354[];
static inline int32_t SfGsWave(int32_t period, int32_t amp, int32_t phase)
{
    return rsin((D_80122354[0] % period) * 4096 / period + phase) * amp / 4096;
}

void iGameCameraScrimUpdate(uint8_t *cam)
{
    extern int32_t D_80122354[];
    extern int16_t D_8012E2C4[];
    extern uint8_t D_8012D1C0[][32];
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void EGSFrameSetRotationMatrix(uint8_t *frame, uint8_t *parent, SfGsMatrix *m);
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *poly);
    extern SfGsMatrix *MulMatrix0(SfGsMatrix *a, SfGsMatrix *b, SfGsMatrix *out);
    extern void sf3_rotation_ease_update(uint8_t *cam);
    SfGsVec base;
    SfGsVec out;
    SfGsMatrix *mat;
    uint8_t **slot;
    uint8_t *disp;
    uint8_t *cursor;
    int32_t i;
    int32_t k;
    int32_t fade;
    int32_t t;

    if ((uint8_t)(cam[0x132C] + 1) >= 2) {
        mat = **(SfGsMatrix ***)cam;
        base.vx = mat->t[0];
        base.vy = mat->t[1];
        base.vz = mat->t[2];
        base.vy = -base.vy;
        for (i = 0, cursor = cam, fade = 0; i < 2; cursor += 4, i++, fade += 0x333) {
            /* Keep the retail cursor base and loop index live independently. */
            __asm__ ("" : "=r"(cursor) : "0"(cursor), "r"(i));
            if (*(uint8_t **)(cursor + 4896) != NULL) {
                if (i) {
                    int32_t x, mask;
                    t = 0x1000 - fade;
                    mask = -(t > 0);
                    x = base.vx;
                    __asm__ ("" : "=r"(x) : "0"(x), "r"(mask));
                    out.vx = EGSMathFIXMul(x, t & mask);
                    out.vy = base.vy;
                    __asm__ ("" : "=r"(t) : "0"(t));
                    out.vz = EGSMathFIXMul(base.vz, SF_GS_POS(t));
                    out.vy = base.vy;
                } else {
                    SfGsVec d;
                    SfGsVec s;

                    mat = **(SfGsMatrix ***)cam;
                    d.vx = mat->m[0][2];
                    d.vy = mat->m[1][2];
                    d.vz = mat->m[2][2];
                    d.vy = -d.vy;
                    s.vx = EGSMathFIXMul(d.vx, 0x20);
                    s.vy = EGSMathFIXMul(d.vy, 0x20);
                    s.vz = EGSMathFIXMul(d.vz, 0x20);
                    out.vx = base.vx + s.vx;
                    out.vy = base.vy + s.vy;
                    out.vz = base.vz + s.vz;
                }
                EGSFrameSetPosition(*(SfFrame **)(*(uint8_t **)(cursor + 4896) + 0xC), NULL, (uint32_t *)&out);
            }
            __asm__ ("" : : "r"(i));
        }
        if (D_8012E2C4[0] == 2) {
            SfGsVec save;
            SfGsVec ang;
            SfGsMatrix mz;
            SfGsMatrix my;
            SfGsMatrix mx;
            SfGsMatrix m;

            memset(&ang, 0, sizeof(ang));
            ang.vx = SfGsWave(2580, 26, 0x400) + SfGsWave(320, 20, 0x400);
            ang.vy = SfGsWave(2580, 227, 0) + SfGsWave(320, 22, 0);
            ang.vz = SfGsWave(1460, 22, -0x800) + SfGsWave(300, 11, 0);
            save = ang;
            ang.vx = save.vx;
            ang.vy = 0;
            ang.vz = 0;
            sfRot(&ang.vx, &mx);
            ang.vx = 0;
            ang.vy = save.vy;
            ang.vz = 0;
            sfRot(&ang.vx, &my);
            ang.vx = 0;
            ang.vy = 0;
            ang.vz = save.vz;
            sfRot(&ang.vx, &mz);
            MulMatrix0(&mz, &my, &m);
            MulMatrix0(&mx, &m, &m);
            for (i = 0; i < 2; i++) {
                if (((uint8_t **)(cam + 4896))[i] != NULL)
                    EGSFrameSetRotationMatrix(*(uint8_t **)(((uint8_t **)(cam + 4896))[i] + 0xC), NULL, &m);
            }
        }
        sf3_rotation_ease_update(cam);
    }
    if (*(int32_t *)(cam + 0x1328) != 0) {
        disp = *(uint8_t **)cam;
        if (*(int32_t *)(cam + 0x1328) < 0) {
            for (k = 0; k < 13; k++)
                EGSDisplayAddPoly(disp, D_8012D1C0[k]);
            *(int32_t *)(cam + 0x1328) = abs(*(int32_t *)(cam + 0x1328));
        } else if (*(int32_t *)(cam + 0x1328) > 0) {
            for (k = 0; k < 13; k++)
                EGSDisplayDeletePoly((SfAddress)disp, D_8012D1C0[k]);
            *(int32_t *)(cam + 0x1328) = -*(int32_t *)(cam + 0x1328);
        }
    }
}