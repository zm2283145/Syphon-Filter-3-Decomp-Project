#include <stdint.h>

/* SF3 retail INIT +0xF9B4, 360 bytes. Ported from SF2
 * src/recovered/overlay_sweep_round41.c. Builds the 32-by-16 RGB15 shadow
 * texture using radial and Chebyshev-distance falloff. */
void ShadowCreateTexture(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SVec;
    extern uint16_t shadowTexture_8016FAB8[32][16];
    extern void EGSMath_VectorModulus(SVec *v, int32_t *len);
    SVec v;
    int32_t len;
    int32_t x, y, a, ax, ay, c, tv, rv;

    for (y = 0; y < 32; y++) {
        for (x = 0; x < 16; x++) {
            v.vx = (x - 7) << 9;
            v.vy = y * 256 - 0xF00;
            v.vz = 0;
            EGSMath_VectorModulus(&v, &len);
            a = (0x1000 - len) * 155 / 8192;
            ax = v.vx;
            ay = v.vy;
            c = (ax >= 0) ? ax : -ax;
            ay = (ay >= 0) ? ay : -ay;
            if (c < ay) {
                c = ay;
            }
            a = a * (0x1000 - c / 2) / 4096;
            tv = (0 < a);
            tv = a & -tv;
            if (tv < 31) {
                rv = tv;
            } else {
                rv = 31;
            }
            a = rv;
            shadowTexture_8016FAB8[y][x] = (a << 10) | ((a << 5) | 0x8000) | a;
        }
    }
}
