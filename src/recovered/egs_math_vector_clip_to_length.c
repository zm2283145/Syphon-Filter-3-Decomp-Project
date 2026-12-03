/* EGSMathFIX_VectorClipToLength / EGSMathINT_VectorClipToLength: names from the SF2 prototype SYPHON.MAP (SF3 0x800237B4 /
 * 0x800238BC, identical code). Scales 'v' to length |max| when it is longer (EGSMathFIXDiv by the modulus, then
 * EGSMathFIXMul by |max|), copies it otherwise; max == 0 gives the zero vector. Returns 0. |max| uses the abs builtin
 * (gcc's single-insn abssi2 lets the modulus load move ahead of it, as in retail). */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfVector;
extern void EGSMath_VectorModulus(SfVector *v, int32_t *len);
extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern int abs(int);

int32_t EGSMathFIX_VectorClipToLength(SfVector *v, int32_t max, SfVector *out)
{
    int32_t len;

    if (max == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
    } else {
        EGSMath_VectorModulus(v, &len);
        max = abs(max);
        if (max < len) {
            out->vx = EGSMathFIXDiv(v->vx, len);
            out->vy = EGSMathFIXDiv(v->vy, len);
            out->vz = EGSMathFIXDiv(v->vz, len);
            out->vx = EGSMathFIXMul(out->vx, max);
            out->vy = EGSMathFIXMul(out->vy, max);
            out->vz = EGSMathFIXMul(out->vz, max);
        } else {
            *out = *v;
        }
    }
    return 0;
}
int32_t EGSMathINT_VectorClipToLength(SfVector *v, int32_t max, SfVector *out)
{
    int32_t len;

    if (max == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
    } else {
        EGSMath_VectorModulus(v, &len);
        max = abs(max);
        if (max < len) {
            out->vx = EGSMathFIXDiv(v->vx, len);
            out->vy = EGSMathFIXDiv(v->vy, len);
            out->vz = EGSMathFIXDiv(v->vz, len);
            out->vx = EGSMathFIXMul(out->vx, max);
            out->vy = EGSMathFIXMul(out->vy, max);
            out->vz = EGSMathFIXMul(out->vz, max);
        } else {
            *out = *v;
        }
    }
    return 0;
}