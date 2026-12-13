#include "sf3/recovered.h"

/* SF3 MAIN 0x800B8958 (1164 bytes). iCollisionGetIntersectSphere2FacePlane: SF2 prototype SYPHON.MAP name
 * (SF2 0x800B0324). Intersects a moving sphere with a collision face's plane and records the contact point.
 * Fresh C from the SF3 disassembly; no SF1/SF2 source exists. Whole function rebuilds byte-exact against
 * SF3 retail; copilot sweep round 16. */

#define TOGGLE4(f) ((f) = ((f) & ~0x10) | ((((f) >> 4) & 1) ^ 1) << 4)

void iCollisionGetIntersectSphere2FacePlane(uint8_t *data)
{
    typedef struct { int32_t vx, vy, vz, pad; } V;
    typedef struct {
        int32_t point[3];
        uint8_t pad_0c[4];
        int32_t radius_10;
        int32_t position[3];
        uint8_t pad_20[4];
        uint8_t *face_24;
        int32_t above_28;
        int32_t below_2c;
        uint8_t pad_30[8];
        uint32_t flags_38;
        int32_t dist_3c;
        int32_t center_40;
        int32_t out_44[3];
    } Info;
    Info *info = (Info *)data;
    V n, c, rel, tmp, sum;
    int32_t d0, d1;
    int32_t *pd0 = &d0, *pd1 = &d1;
    int32_t r, i, t;
    uint32_t flags;

    info->flags_38 &= ~8;
    info->flags_38 &= ~0x10;
    n.vx = (*(int16_t **)(info->face_24 + 8))[0];
    n.vy = (*(int16_t **)(info->face_24 + 8))[1];
    n.vz = (*(int16_t **)(info->face_24 + 8))[2];
    c.vx = info->position[0] / 4096;
    c.vy = info->position[1] / 4096;
    c.vz = info->position[2] / 4096;
    rel.vx = info->point[0] - (*(int16_t **)(info->face_24 + 0x18))[0];
    rel.vy = info->point[1] - (*(int16_t **)(info->face_24 + 0x18))[1];
    rel.vz = info->point[2] - (*(int16_t **)(info->face_24 + 0x18))[2];
    d0 = -(c.vx * n.vx + c.vy * n.vy + c.vz * n.vz);
    d1 = rel.vx * n.vx + rel.vy * n.vy + rel.vz * n.vz;
    rel.vx <<= 12;
    rel.vy <<= 12;
    rel.vz <<= 12;
    r = *(int32_t *)(data + 0x10) << 12;
    flags = info->flags_38;
    if (!(flags & 1)) {
        if ((flags & 2) || d0 >= 0) {
            if (d1 - d0 - r <= info->above_28 && d1 >= -info->below_2c)
                info->flags_38 = flags | 8;
        }
    } else {
        if (d1 < 0) {
            d0 = -d0;
            d1 = -d1;
            ((struct { uint32_t lo : 4; uint32_t b4 : 1; uint32_t hi : 27; } *)&info->flags_38)->b4 ^= 1;
        }
        for (i = 0; i < 2; i++) {
            flags = info->flags_38;
            if ((flags & 2) || d0 >= 0) {
                if (d1 - d0 - r <= info->above_28 && d1 >= -info->below_2c) {
                    info->flags_38 = flags | 8;
                    break;
                }
            }
            d0 = -d0;
            d1 = -d1;
            ((struct { uint32_t lo : 4; uint32_t b4 : 1; uint32_t hi : 27; } *)&info->flags_38)->b4 ^= 1;
        }
    }
    if (info->flags_38 & 8) {
        info->dist_3c = d1;
        info->center_40 = d0;
        if (d0 == 0 || (info->flags_38 & 4)) {
            tmp.vx = EGSMathFIXMul(n.vx, d0 - d1);
            tmp.vy = EGSMathFIXMul(n.vy, d0 - d1);
            tmp.vz = EGSMathFIXMul(n.vz, d0 - d1);
            sum.vx = info->position[0] + tmp.vx;
            sum.vy = info->position[1] + tmp.vy;
            sum.vz = info->position[2] + tmp.vz;
        } else {
            V a, b;

            a.vx = EGSMathFIXMul(n.vx, -r);
            a.vy = EGSMathFIXMul(n.vy, -r);
            a.vz = EGSMathFIXMul(n.vz, -r);
            {
                int32_t *scale_p = &t;
                *scale_p = EGSMathFIXDiv(d1 - r, d0);
            }
            {
                int32_t *out = &b.vx;
                out[0] = EGSMathFIXMul(info->position[0], t);
                out[1] = EGSMathFIXMul(info->position[1], t);
                out[2] = EGSMathFIXMul(info->position[2], t);
            }
            sum.vx = a.vx + b.vx;
            sum.vy = a.vy + b.vy;
            sum.vz = a.vz + b.vz;
        }
        info->out_44[0] = rel.vx + sum.vx;
        info->out_44[1] = rel.vy + sum.vy;
        info->out_44[2] = rel.vz + sum.vz;
    }
}
