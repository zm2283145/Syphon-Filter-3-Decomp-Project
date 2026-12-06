#include "sf3/recovered.h"

/* SF3 MAIN 0x80018728 (580 bytes). sf_func_80018728 (no attested name; other SF3 rows call this address under the
 * guess iEGSDisplayGMDApply): twin of SF2 sf_func_800182E0 (opcode shape identical, 580 bytes), ported unchanged from
 * SF2 claude/sf2-match-main 6418a5a (src/recovered/sf2_claude_main_r22.c); SF3 symbol addresses only. GMD face facing
 * test (descriptive guess; SF3 uses the guessed name iEGSDisplayGMDApply for its copy): for a face record whose vertex
 * count (+0x14) is not 3 and when the test flag is set, transforms the four vertices (+0x18 pointers to int16 x/y/z, y
 * negated) to screen space, and for each of the two triangles (0,1,3) and (1,2,3) that is not wholly in front (some
 * screen z <= 0) takes the screen-space cross product z with OuterProduct0 and returns 0 when its sign disagrees with
 * the ccw flag; otherwise returns 1. Fresh C; the edge vectors are filled completely and their z cleared afterwards
 * (b.z then a.z), and the cross-product z is read into a local */
int32_t sf_func_80018728(uint8_t *poly, int32_t unused, uint8_t test, uint8_t ccw)
{
    typedef struct { int32_t x, y, z, pad; } SfQuadVec;
    typedef struct { int16_t x, y, z; } SfQuadPoint;
    extern void EGSDisplayTransformWorldToScreen(SfQuadVec *world, SfQuadVec *screen);
    extern void OuterProduct0(SfQuadVec *a, SfQuadVec *b, SfQuadVec *out);
    SfQuadVec w;
    SfQuadVec s[4];
    SfQuadVec a;
    SfQuadVec b;
    SfQuadVec c;
    SfQuadVec a2;
    SfQuadVec b2;
    SfQuadVec c2;
    int32_t n;
    int32_t i;
    int32_t z;
    SfQuadPoint **v;

    n = *(int32_t *)(poly + 20);
    v = (SfQuadPoint **)(poly + 24);
    if (n == 3 || !test)
        return 1;
    for (i = 0; i < n; i++) {
        w.x = v[i]->x;
        w.y = v[i]->y;
        w.z = v[i]->z;
        w.y = -w.y;
        EGSDisplayTransformWorldToScreen(&w, &s[i]);
        s[i].y = -s[i].y;
    }
    if (s[0].z <= 0 || s[1].z <= 0 || s[3].z <= 0) {
        a.x = s[0].x - s[1].x;
        a.y = s[0].y - s[1].y;
        a.z = s[0].z - s[1].z;
        b.x = s[3].x - s[1].x;
        b.y = s[3].y - s[1].y;
        b.z = s[3].z - s[1].z;
        b.z = 0;
        a.z = 0;
        OuterProduct0(&a, &b, &c);
        z = c.z;
        if (z > 0 && !ccw)
            return 0;
        if (z < 0 && ccw)
            return 0;
    }
    if (s[1].z <= 0 || s[2].z <= 0 || s[3].z <= 0) {
        a2.x = s[1].x - s[2].x;
        a2.y = s[1].y - s[2].y;
        a2.z = s[1].z - s[2].z;
        b2.x = s[3].x - s[2].x;
        b2.y = s[3].y - s[2].y;
        b2.z = s[3].z - s[2].z;
        b2.z = 0;
        a2.z = 0;
        OuterProduct0(&a2, &b2, &c2);
        z = c2.z;
        if (z > 0 && !ccw)
            return 0;
        if (z < 0 && ccw)
            return 0;
    }
    return 1;
}
