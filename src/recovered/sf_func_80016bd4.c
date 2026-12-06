/* SF3 MAIN 0x80016BD4: ported from SF2 src/recovered/sf2_sweep_round11.c (sf_func_80016778) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: sf_func_800169C8->EGSFastInitFaceList. */
#include "sf2/recovered.h"

/* sf_func_80016BD4: Updates the point light sources for a camera, following their attached objects and the player light. */
void sf_func_80016BD4(uint8_t *cam)
{
    typedef struct {
        int32_t w0;
        int32_t w4;
        uint8_t *w8;
        int32_t w12;
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t h22;
        int32_t w24;
        int32_t w28;
        int32_t w32;
        int32_t w36;
        uint8_t *obj;
    } PointSource;
    typedef struct { int32_t vx, vy, vz; } Vec;
    extern int32_t gPointSourceCount;
    extern PointSource gPointSourceArray[];
    extern void EGSFastInitFaceList(uint8_t *cam);
    int32_t i;

    for (i = 0; i < gPointSourceCount; i++) {
        PointSource *ps = &gPointSourceArray[i];
        uint8_t *obj = ps->obj;
        uint8_t *src = ps->w8;
        int32_t v;

        if (i == 1 || obj != 0) {
        int32_t *pos = 0;
        if (i == 1) {
            pos = (int32_t *)(*(int32_t *)(src + 12) + 20);
            *(int32_t *)(src + 40) = 0;
            src[10] |= 2;
            ps->w4 = *(int32_t *)(src + 12);
        } else {
            ps->w4 = *(int32_t *)(obj + 12);
            pos = (int32_t *)(ps->w4 + 20);
            if (obj == *(uint8_t **)(cam + 156)) {
                *(int32_t *)(obj + 40) = 0;
                obj[10] |= 2;
            } else {
                ps->w8 = 0;
            }
        }
        ps->w12 = 0;
        ps->x = pos[0];
        v = pos[1];
        if (i != 1)
            if (i != 0)
                v += 128;
        ps->y = v;
        ps->z = pos[2];
        ps->w24 = 0;
        ps->w36 = 0;
        ps->w32 = 0;
        ps->w28 = 0;
        if (i != 1) {
            v = gCollideXZ;
            ps->h22 = v;
            if (i != 0)
                ps->h22 = v - 140;
        } else
            ps->h22 = gCollideXZ + 64;
        if (obj != 0 && (obj[10] & 0x10)) {
            ps->w12 = *(int32_t *)(*(int32_t *)(obj + 16) + 28);
            if (i != 0) {
                int16_t *p = **(int16_t ***)(obj + 24);
                Vec t;
                t.vx = p[2];
                t.vy = p[5];
                t.vz = p[8];
                t.vy = -t.vy;
                ps->x -= t.vx >> 5;
                ps->z -= t.vz >> 5;
            }
        }
    }
    }
    gPointSourceArray[gPointSourceCount].w4 = 0;
    EGSFastInitFaceList(cam);
}
