/* SF3 unit: value_modulus | EGSMath_ValueModulus */
#include "sf3/recovered.h"

int32_t EGSMath_ValueModulus(int32_t value, int32_t period, int32_t *output)
{
    int32_t current;
    *output = value;
    if (period == 0)
        return 1;
    if (value < 0)
        *output = (int32_t)((uint32_t)value + (uint32_t)period);
    else if (value >= period)
        *output = (int32_t)((uint32_t)value - (uint32_t)period);
    current = *output;
    if (current < 0 || current >= period)
        *output = current % period;
    return 0;
}

/* SF3 unit: math_value_tan | EGSMath_ValueTan */
#include "sf3/recovered.h"

uint32_t EGSMath_ValueTan(int32_t value, int32_t *output)
{
    int32_t sine = rsin(value);
    int32_t cosine = rcos(value);

    if (!cosine) {
        *output = 0;
        return 7;
    }
    *output = EGSMathFIXDiv(sine, cosine);
    return 0;
}

/* SF3 unit: position | EGSMath_VectorINTtoFIX */
#include "sf3/recovered.h"

uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output)
{
    output[0] = input[0] << 12;
    output[1] = input[1] << 12;
    output[2] = input[2] << 12;
    return 0;
}

/* SF3 unit: vector_modulus_normalize | EGSMath_VectorGetModulusAndNormalize */
#include "sf3/recovered.h"

uint32_t EGSMath_VectorGetModulusAndNormalize(const SfOffset4 *vector,
                                             uint32_t *normal)
{
    SfOffset4 local;
    volatile uint32_t dot;
    register uint32_t first __asm__("$16");
    uint32_t second, third;
    local = *vector;
    GTEMath_VectorNormal(local.word, normal);
    first = (uint32_t)EGSMathFIXMul((int32_t)local.word[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)local.word[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)local.word[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    dot = first;
    return first & (0u - ((int32_t)first > 0));
}

/* SF3 unit: egs_math_vector_modulus | EGSMath_VectorModulus */
#include "sf3/recovered.h"

/* EGSMath_VectorModulus: SYPHON.MAP name. Length of an integer vector into *out: components beyond 1712317 fall back
 * to the fuzzy distance from the origin (EGSGeometry_GetFuzzyDistancePoint2Point); all below 26755 use the exact
 * integer square root of the sum of squares (SquareRoot0); otherwise the squares are taken in 20.12 fixed point
 * (EGSMathFIXMul, zero components skipped) and SquareRoot12 is used. Returns 0. */
typedef struct { int32_t vx, vy, vz, pad; } SfModulusVec;
extern int32_t SquareRoot0(int32_t v);
extern int32_t SquareRoot12(int32_t v);

int32_t EGSMath_VectorModulus(int32_t *v, int32_t *out)
{
    SfModulusVec sq = { 0, 0, 0, 0 };
    SfModulusVec origin = { 0, 0, 0, 0 };
#define EGS_ABS(a) abs(a)
    if (EGS_ABS(v[0]) > 1712317 || EGS_ABS(v[1]) > 1712317 || EGS_ABS(v[2]) > 1712317) {
        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)&origin, v, out);
        return 0;
    }
    if (EGS_ABS(v[0]) >= 26755 || EGS_ABS(v[1]) >= 26755 || EGS_ABS(v[2]) >= 26755) {
        if (v[0] != 0)
            sq.vx = EGSMathFIXMul(v[0], v[0]);
        if (v[1] != 0)
            sq.vy = EGSMathFIXMul(v[1], v[1]);
        if (v[2] != 0)
            sq.vz = EGSMathFIXMul(v[2], v[2]);
        *out = SquareRoot12(sq.vx + sq.vy + sq.vz);
    } else {
        *out = SquareRoot0(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    }
    return 0;
}

/* SF3 unit: egs_math_vector_fuzzy_modulus | EGSMath_VectorFuzzyModulus */
#include "sf3/recovered.h"

/* EGSMath_VectorFuzzyModulus: SYPHON.MAP name. Cheap vector length estimate: sorts the absolute components so the
 * largest comes first (generic alignment-aware swap macro, as in the original engine) and returns
 * max + (other two) / 4 in *out. Returns 1. */
int EGSMath_VectorFuzzyModulus(int32_t *v, int32_t *out)
{
#define EGS_SWAP(x, y) \
    { \
        uint8_t *pa_ = (uint8_t *)&(x); \
        uint8_t *pb_ = (uint8_t *)&(y); \
        uint32_t n_ = sizeof(x); \
        int w_; \
        uint32_t al_ = (uint32_t)pa_ | (uint32_t)pb_ | n_; \
        if (al_ & 1) \
            w_ = 1; \
        else if (al_ & 2) \
            w_ = 2; \
        else \
            w_ = 4; \
        n_ /= w_; \
        while (n_--) { \
            switch (w_) { \
            case 4: { uint32_t t_ = *(uint32_t *)pa_; *(uint32_t *)pa_ = *(uint32_t *)pb_; *(uint32_t *)pb_ = t_; } break; \
            case 2: { uint16_t t_ = *(uint16_t *)pa_; *(uint16_t *)pa_ = *(uint16_t *)pb_; *(uint16_t *)pb_ = t_; } break; \
            case 1: { uint8_t t_ = *pa_; *pa_ = *pb_; *pb_ = t_; } break; \
            } \
            pa_ += w_; \
            pb_ += w_; \
        } \
    }
    int32_t a[3];
    int32_t y;
    int32_t z;

    a[0] = abs(v[0]);
    y = abs(v[1]);
    z = abs(v[2]);
    a[1] = y;
    a[2] = z;
    if (a[0] < a[1])
        EGS_SWAP(a[0], a[1]);
    if (a[0] < a[2])
        EGS_SWAP(a[0], a[2]);
    *out = a[0] + ((a[1] + a[2]) >> 2);
    return 1;
#undef EGS_SWAP
}

/* SF3 unit: egs_math_int_vector_scale_to_length | EGSMathINT_VectorScaleToLength */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsmath_int_vector_scale_to_length.c; names from the SF2 SYPHON.MAP. */

int EGSMathINT_VectorScaleToLength(int *in, int length, int *out)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int modulus;
    int m;

    EGSMath_VectorModulus(in, &modulus);
    m = modulus;
    if (m == 0) {
        return 7;
    }
    out[0] = in[0] * length / m;
    out[1] = in[1] * length / m;
    out[2] = in[2] * length / m;
    return 0;
}

/* SF3 unit: egs_math_fix_vector_scale_to_length | EGSMathFIX_VectorScaleToLength */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsmath_fix_vector_scale_to_length.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSMathFIX_VectorScaleToLength(int *vec, int length, int *out)
{
    extern void EGSMath_VectorModulus(int *, int *);
    int v[3];
    int mod;
    int *p = v;
    EGSMath_VectorModulus(vec, &mod);
    if (mod != 0) {
        p[0] = EGSMathFIXDiv(vec[0], mod);
        p[1] = EGSMathFIXDiv(vec[1], mod);
        p[2] = EGSMathFIXDiv(vec[2], mod);
        out[0] = EGSMathFIXMul(v[0], length);
        out[1] = EGSMathFIXMul(v[1], length);
        out[2] = EGSMathFIXMul(v[2], length);
        return 0;
    }
    return 7;
}

/* SF3 unit: egs_math_vector_clip_to_length | EGSMathFIX_VectorClipToLength EGSMathINT_VectorClipToLength */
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
/* SF3 unit: math_vector_apply_reverse | EGSMath_VectorApplyReverseMatrix */
#include "sf3/recovered.h"

uint32_t EGSMath_VectorApplyReverseMatrix(const uint32_t *vector,
                                          const SfMatrixView32 *matrix,
                                          uint32_t *output)
{
    SfMatrixView32 inverse;

    EGSMath_MatrixInvert(matrix, &inverse);
    ApplyMatrixLV((const uint8_t *)&inverse, vector, output);
    output[0] += inverse.translation[0];
    output[1] += inverse.translation[1];
    output[2] += inverse.translation[2];
    return 0;
}

/* SF3 unit: vector_xz_component | EGSMathFIX_VectorGetXZComponent */
#include "sf3/recovered.h"

int32_t SquareRoot12(int32_t value);

int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input, int32_t *output)
{
    int32_t squared[2];
    int32_t first = EGSMathFIXMul((int32_t)input->word[0],
                                  (int32_t)input->word[0]);
    int32_t z = (int32_t)input->word[2];
    squared[0] = first;
    squared[1] = EGSMathFIXMul(z, z);
    *output = SquareRoot12((int32_t)((uint32_t)squared[0] +
                                     (uint32_t)squared[1]));
    return 0;
}

/* SF3 unit: egs_math_rotation_matrix_orthonormalize_yxz | EGSMath_RotationMatrixOrthonormalizeYXZ */
#include "sf3/recovered.h"

/* EGSMath_RotationMatrixOrthonormalizeYXZ: SF2 SYPHON.MAP name by position (324 bytes in both games). Re-orthonormalises
 * a rotation matrix (MATRIX layout, int16 3x3) keeping the Y column: normalises column 1, rebuilds column 2 as
 * column0 x column1 (normalised) and column 0 as column1 x column2, and writes the result to 'out'. Returns 0. */
int32_t EGSMath_RotationMatrixOrthonormalizeYXZ(int16_t *m, int16_t *out)
{
    extern void OuterProduct12(int32_t *a, int32_t *b, int32_t *r);
    int32_t c0[4];
    int32_t c1[4];
    int32_t c2[4];

    c0[0] = m[0];
    c0[1] = m[3];
    c0[2] = m[6];
    c1[0] = m[1];
    c1[1] = m[4];
    c1[2] = m[7];
    c2[0] = m[2];
    c2[1] = m[5];
    c2[2] = m[8];
    GTEMath_VectorNormal((uint32_t *)c1, (uint32_t *)c1);
    OuterProduct12(c0, c1, c2);
    GTEMath_VectorNormal((uint32_t *)c2, (uint32_t *)c2);
    OuterProduct12(c1, c2, c0);
    out[0] = c0[0];
    out[3] = c0[1];
    out[6] = c0[2];
    out[1] = c1[0];
    out[4] = c1[1];
    out[7] = c1[2];
    out[2] = c2[0];
    out[5] = c2[1];
    out[8] = c2[2];
#ifdef SF_PS1_MATCHING
    /* Retail finishes writing the matrix before clearing the return register. */
    __asm__("" ::: "memory", "$2");
#endif
    return 0;
}
/* SF3 unit: math_matrix_invert | EGSMath_MatrixInvert */
#include "sf3/recovered.h"

uint32_t EGSMath_MatrixInvert(const SfMatrixView32 *input,
                             SfMatrixView32 *output)
{
    SfVectorWords12 translation;

    TransposeMatrix((const uint8_t *)input, (uint8_t *)output);
    output->translation[0] = input->translation[0];
    output->translation[1] = input->translation[1];
    output->translation[2] = input->translation[2];
    translation.word[0] = input->translation[0];
    translation.word[1] = input->translation[1];
    translation.word[2] = input->translation[2];
    translation.word[0] = 0u - translation.word[0];
    translation.word[1] = 0u - translation.word[1];
    translation.word[2] = 0u - translation.word[2];
    ApplyMatrixLV((const uint8_t *)output, translation.word, translation.word);
    output->translation[0] = translation.word[0];
    output->translation[1] = translation.word[1];
    output->translation[2] = translation.word[2];
    return 0;
}

/* SF3 unit: integer_linear | EGSMathINT_Solve2LinearEquationsIn2Unknowns */
#include "sf3/recovered.h"

int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input,uint32_t *output)
{
    int32_t a=SF_LINEAR_READ(input,0),b=SF_LINEAR_READ(input,1),c=SF_LINEAR_READ(input,2);
    int32_t d=SF_LINEAR_READ(input,3),e=SF_LINEAR_READ(input,4),f=SF_LINEAR_READ(input,5);
    uint32_t determinant=SF_LINEAR_PRODUCT(b,d)-SF_LINEAR_PRODUCT(e,a);
    SF_LINEAR_WRITE(output,2,determinant);
    SF_LINEAR_WRITE(output,0,determinant);
    SF_LINEAR_WRITE(output,1,SF_LINEAR_PRODUCT(f,b)-SF_LINEAR_PRODUCT(c,e));
    SF_LINEAR_WRITE(output,3,SF_LINEAR_PRODUCT(c,d)-SF_LINEAR_PRODUCT(f,a));
    return SF_LINEAR_READ(output,0)==0;
}

/* SF3 unit: int_value_get_scale | EGSMathINT_ValueGetScaleForMultiplication */
#include "sf3/recovered.h"

int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value, uint32_t *output)
{
    value = (int32_t)(value < 0 ? -(long long)value : (long long)value);
    if (value <= 0x4000)
        output[0] = 0;
    else if (value <= 0x40000)
        output[0] = 4;
    else if (value <= 0x400000)
        output[0] = 8;
    else if (value <= 0x4000000)
        output[0] = 12;
    else
        output[0] = 17;
    return 0;
}

/* SF3 unit: egs_math_solve3_linear_equations | EGSMathINT_Solve3LinearEquationsIn3Unknowns */
#include <stdint.h>

/* EGSMathINT_Solve3LinearEquationsIn3Unknowns 0x80023DA8 (1,772 B; SF2 name, twin of the SF2 routine of the same name, whose
 * source is ~100 asm statements - none of it used). Fresh C: picks a pivot row order with non-zero diagonal, eliminates x
 * (rows pivot/next and pivot/other), rescales each stage with EGSMathINT_ValueGetScaleForMultiplication (abs/max of the
 * coefficients, power-of-two divide), eliminates y, and writes the x/y/z numerators and denominators to out[0..5]; returns 0
 * when the x, y and z denominators are all non-zero, else 1.
 * Retail evidence: NOT hand-written asm - the 'nop; nop; mult' pairs are the assembler's mflo->mult hazard fill; the rest is
 * normal gcc-2.7.2 output (--expand-div break sequences). KEY: the matrix parameter is NOT const (const marks the loads
 * unchanging, so the tail's m-row loads float above the out[0] store; retail keeps them after it).
 * FORCED: 1 construct (owner rules 2026-12-13, last resort; row "forced_match"): register hint $20 on y_rhs. Natural
 * global-alloc priorities are a hair off (y_rhs 14/33 = 0.4242 vs the matrix pointer 72/170 = 0.4235), so y_rhs takes s3
 * and the matrix pointer s4 (retail: matrix s3, ab_y / y_rhs s4).
 * Natural attempts: ~60 compiles over rounds 16-17. Best natural: 3 words (local/r17/so52.c: correct registers, but the
 * out[3] store is written last, so the store order differs) / 31 words with the retail store order (local/r17/so49.c). */

extern int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value, uint32_t *shift);

extern int abs(int);
#define ABS(r, x) ((r) = abs(x))
#define MAX(r, a, b) do { (r) = (a); if ((a) < (b)) (r) = (b); } while (0)

int32_t EGSMathINT_Solve3LinearEquationsIn3Unknowns(int32_t (*m)[4], int32_t *out)
{
    int32_t i, pass, pivot, next, other, adj;
    int32_t ab_y, ab_z, ab_r, ac_y, ac_z, ac_r;
    int32_t y_den, zy;
    register int32_t y_rhs __asm__("$20"); /* FORCED: register hint */
    uint32_t shift;

    for (i = 0; i < 3; i++) {
        pass = 0;
        pivot = i;
        adj = i + 1 < 3 ? i + 1 : 0;
        for (; pass < 2; pass++) {
            if (pass == 0) {
                next = adj;
                other = next + 1 < 3 ? next + 1 : 0;
            } else {
                other = adj;
                next = other + 1 < 3 ? other + 1 : 0;
            }
            if (m[i][0] && m[next][1] && m[other][2])
                break;
        }
        if (m[pivot][0] && m[next][1] && m[other][2])
            break;
    }
    ab_y = m[pivot][1] * m[next][0] - m[pivot][0] * m[next][1];
    ab_z = m[pivot][2] * m[next][0] - m[pivot][0] * m[next][2];
    ab_r = m[pivot][3] * m[next][0] - m[pivot][0] * m[next][3];
    ac_y = m[pivot][1] * m[other][0] - m[pivot][0] * m[other][1];
    ac_z = m[pivot][2] * m[other][0] - m[pivot][0] * m[other][2];
    ac_r = m[pivot][3] * m[other][0] - m[pivot][0] * m[other][3];
    {
        int32_t m_ay, m_az, m_ar, m_cy, m_cz, m_cr, max;

        ABS(m_ay, ab_y);
        ABS(m_az, ab_z);
        ABS(m_ar, ab_r);
        ABS(m_cy, ac_y);
        ABS(m_cz, ac_z);
        ABS(m_cr, ac_r);

        if (m_cz < m_cr)
            m_cz = m_cr;
        MAX(max, m_cy, m_cz);
        MAX(m_cz, m_ar, max);
        MAX(max, m_az, m_cz);
        if (m_ay < max)
            m_ay = max;
        max = m_ay;
        EGSMathINT_ValueGetScaleForMultiplication(max, &shift);
    }
    if (shift) {
        int32_t d = 1 << shift;

        ab_y /= d;
        ab_z /= d;
        ab_r /= d;
        ac_y /= d;
        ac_z /= d;
        ac_r /= d;
    }
    ac_z = ab_z * ac_y - ab_y * ac_z;
    ac_r = ab_r * ac_y - ab_y * ac_r;
    {
        int32_t m_d, m_r;

        ABS(m_d, ac_z);
        ABS(m_r, ac_r);

        if (m_d < m_r)
            m_d = m_r;
        EGSMathINT_ValueGetScaleForMultiplication(m_d, &shift);
    }
    if (shift) {
        int32_t d = 1 << shift;

        ac_z /= d;
        ac_r /= d;
    }
    y_den = ab_y * ac_z;
    y_rhs = ab_r * ac_z - ab_z * ac_r;
    zy = ab_y * ac_r;
    {
        int32_t m_d, m_r, m_z, max;

        ABS(m_d, y_den);
        ABS(m_z, zy);
        ABS(m_r, y_rhs);

        MAX(max, m_r, m_z);
        if (m_d < max)
            m_d = max;
        max = m_d;
        EGSMathINT_ValueGetScaleForMultiplication(max, &shift);
    }
    if (shift) {
        int32_t d = 1 << shift;

        y_den /= d;
        y_rhs /= d;
        zy /= d;
    }
    out[0] = m[pivot][0] * y_den;
    out[1] = m[pivot][3] * y_den - m[pivot][2] * zy - m[pivot][1] * y_rhs;
    out[2] = y_den;
    out[3] = y_rhs;
    out[4] = ac_z;
    out[5] = ac_r;
    if (out[0]) {
        if (!out[2])
            return 1;
        if (out[4])
            return 0;
    }
    return 1;
}
/* SF3 unit: egs_math_solve_linear2_vector_params | EGSMathINT_SolveLinear2VectorEquationForParameters */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80024494 (324 bytes). EGSMathINT_SolveLinear2VectorEquationForParameters: SF2 prototype SYPHON.MAP name.
 * Port of SF2 claude/sf2-match-main 88f2c84 (src/recovered/sf2_claude_main_r20.c, SF2 0x80023CF0, 324 bytes, opcode
 * shape 1.000), unchanged; SF3 callee addresses only. solves v2 = s*v0 + t*v1 for two parameters: takes the cross
 * product of the first two vectors (OuterProduct0), drops the coordinate of its largest absolute component (z, else x,
 * else y) and passes the remaining two rows of the three vectors as a 2x3 coefficient block to
 * EGSMathINT_Solve2LinearEquationsIn2Unknowns. Fresh C; the input pointer is not const-qualified (a const pointer lets
 * the scheduler hoist the second load above the first store) */
int32_t EGSMathINT_SolveLinear2VectorEquationForParameters(int32_t *input, uint32_t *output)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
    int32_t n[4];
    int32_t c[2][3];
    int32_t i;
    int32_t t;
    int32_t m;

    OuterProduct0(input, input + 4, n);
    n[0] = __builtin_abs(n[0]);
    n[1] = __builtin_abs(n[1]);
    n[2] = __builtin_abs(n[2]);
    t = n[1];
    if (t < n[2])
        t = n[2];
    m = n[0];
    if (m < t)
        m = t;
    if (m == n[2]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4];
            c[1][i] = input[i * 4 + 1];
        }
    } else if (m == n[0]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 1];
            c[1][i] = input[i * 4 + 2];
        }
    } else {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 2];
            c[1][i] = input[i * 4];
        }
    }
    return EGSMathINT_Solve2LinearEquationsIn2Unknowns(&c[0][0], output);
}

/* SF3 unit: linear_vector_parameters | EGSMathINT_SolveLinear3VectorEquationForParameters */
#include "sf3/recovered.h"

extern int32_t EGSMathINT_Solve3LinearEquationsIn3Unknowns(
    const int32_t *input, uint32_t *output);

int32_t EGSMathINT_SolveLinear3VectorEquationForParameters(
    const int32_t *input, uint32_t *output)
{
    int32_t coefficients[12];
    int32_t vector;
    for (vector = 0; vector < 4; ++vector) {
        coefficients[vector] = input[vector * 4];
        coefficients[vector + 4] = input[vector * 4 + 1];
        coefficients[vector + 8] = input[vector * 4 + 2];
    }
    return EGSMathINT_Solve3LinearEquationsIn3Unknowns(coefficients, output);
}

/* SF3 unit: egs_math_value_limit_magnitude | EGSMath_ValueLimitMagnitude */
/* EGSMath_ValueLimitMagnitude: name from the SF2 prototype SYPHON.MAP. The result lives in memory, written through a pointer, as in retail. */
#include <stdint.h>

int32_t EGSMath_ValueLimitMagnitude(int32_t value, int32_t limit)
{
    int32_t result;
    int32_t *p = &result;

    if (value > limit || value < (limit = -limit)) {
        *p = limit;
    } else {
        *p = value;
    }
    return result;
}


