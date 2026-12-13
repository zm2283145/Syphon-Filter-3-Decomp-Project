#include "sf3/recovered.h"

/* InitBxv2: SYPHON.MAP name (SF2 claude/sf2-match-main 7458bee twin, sf2_claude_main_r25.c, opcode shape identical,
 * unchanged; claude match-main round 10). Builds an 8-corner hit box (SVECTOR corners at +4, radius in corner 0's pad)
 * from 32-byte min/max bounds; a damage value other than 0/666 grows the box (positive) or shrinks it along its
 * smallest extent (negative, y+160 when flag is set); otherwise the radius is the largest extent (box off the origin)
 * or twice the largest coordinate. */
void InitBxv2(uint8_t *box, void *bounds, int32_t damage, uint8_t flag)
{
    typedef struct { int32_t x, y, z, pad; } SfBxVec;
    typedef struct { SfBxVec min, max; } SfBxBounds;
    typedef struct { int32_t x, y, z; } SfBxSize;
    typedef struct { int16_t x, y, z, pad; } SfBxSVec;
    SfBxBounds b;
    SfBxSize d;
    SfBxSVec *v = (SfBxSVec *)(box + 4);
    int32_t ext;
    uint8_t grow;
    int32_t r;
    int32_t t;

    b = *(SfBxBounds *)bounds;
    ext = 0;
    if (damage != 0 && damage != 666) {
        grow = damage > 0;
        if (!grow) {
            d.x = b.max.x - b.min.x;
            d.y = b.max.y - b.min.y;
            d.z = b.max.z - b.min.z;
            damage = -damage;
            if (flag)
                b.max.y += 160;
            if (b.max.y == 166) {
                ext = d.y;
            } else {
                int32_t m;
                m = d.y;
                if (d.z < m)
                    m = d.z;
                t = d.x;
                if (m < t)
                    t = m;
                ext = t;
            }
        }
        if (grow || ext == d.x) {
            b.max.x += damage;
            b.min.x -= damage;
        }
        if (grow || ext == d.y) {
            b.max.y += damage;
            b.min.y -= damage;
        }
        if (grow || ext == d.z) {
            b.max.z += damage;
            b.min.z -= damage;
        }
    } else {
        if (b.max.x < 0 || b.max.y < 0 || b.max.z < 0 || b.min.x > 0 || b.min.y > 0 || b.min.z > 0) {
            d.x = b.max.x - b.min.x;
            d.y = b.max.y - b.min.y;
            d.z = b.max.z - b.min.z;
            {
                int32_t m;
                m = d.y;
                if (m < d.z)
                    m = d.z;
                t = d.x;
                if (t < m)
                    t = m;
                r = t;
            }
        } else {
            r = b.max.x;
            t = r; if (t < b.max.y) t = b.max.y; r = t;
            t = r; if (t < b.max.z) t = b.max.z; r = t;
            t = r; if (t < -b.min.x) t = -b.min.x; r = t;
            t = r; if (t < -b.min.y) t = -b.min.y; r = t;
            t = r; if (t < -b.min.z) t = -b.min.z; r = t;
            r *= 2;
        }
        v[0].pad = r;
    }
    *(int32_t *)box = 0;
    *(int32_t *)(box + 68) = 0;
    v[4].x = b.min.x;
    v[4].y = b.min.y;
    v[4].z = b.min.z;
    v[5].x = b.max.x;
    v[5].y = b.min.y;
    v[5].z = b.min.z;
    v[6].x = b.min.x;
    v[6].y = b.min.y;
    v[6].z = b.max.z;
    v[7].x = b.max.x;
    v[7].y = b.min.y;
    v[7].z = b.max.z;
    v[0].x = b.min.x;
    v[0].y = b.max.y;
    v[0].z = b.min.z;
    v[1].x = b.max.x;
    v[1].y = b.max.y;
    v[1].z = b.min.z;
    v[2].x = b.min.x;
    v[2].y = b.max.y;
    v[2].z = b.max.z;
    v[3].x = b.max.x;
    v[3].y = b.max.y;
    v[3].z = b.max.z;
}
