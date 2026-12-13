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