/* SF3 MAIN 0x80052424: ported from SF2 src/recovered/sf2_sweep_round13.c (sf_func_80050EC4) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* iJoystickRescaleDirectionalInput: Builds a steering vector: scales the input by 4096 with Y cleared, then shrinks it by the object's radius relative to its modulus; otherwise returns a sign-based diagonal or axis vector. */
void iJoystickRescaleDirectionalInput(uint8_t *obj, int32_t *in, int32_t flag, int32_t *out) {
    int32_t mod;
    int32_t r;
    int32_t d;
    int32_t k;
    int32_t s;
    /* Register hint: retail keeps the second sign in a1 (in is dead by then); emits no instructions. */
    register int32_t t __asm__("$5");
    int32_t x;
    int32_t h;

    if (flag & 0xFF) {
        h = *(int16_t *)(obj + 0x5E);
        out[0] = in[0] << 12;
        out[1] = in[1] << 12;
        out[2] = in[2] << 12;
        out[1] = 0;
        r = h * 0x7F;
        EGSMath_VectorModulus((int32_t)out, (int32_t)&mod);
        if (r >= mod) {
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        }
        if (mod > 0x7EFFF) {
            GTEMath_VectorNormal((int32_t)out, (int32_t)out);
            return;
        }
        d = mod - r;
        k = EGSMathFIXMul(mod, 0x7F000 - r);
        out[0] = EGSMathFIXMul(out[0], d);
        out[1] = out[1];
        out[2] = EGSMathFIXMul(out[2], d);
        out[0] = EGSMathFIXDiv(out[0], k);
        out[1] = out[1];
        out[2] = EGSMathFIXDiv(out[2], k);
        return;
    }
    out[1] = 0;
    if (in[0] != 0 && in[2] != 0) {
        s = 1; if (in[0] <= 0) s = in[0] >> 31;
        out[0] = s * 0xB50;
        t = 1; if (in[2] <= 0) t = in[2] >> 31;
        out[2] = t * 0xB50;
    } else {
        x = in[0]; if (x > 0) x = 1; else x >>= 31;
        out[0] = x << 12;
        x = in[2]; if (x > 0) x = 1; else x >>= 31;
        out[2] = x << 12;
    }
}
