#include "sf3/recovered.h"

/* SF3 MAIN 0x8007793C (968 bytes). ParticleDisplayPolyFlat: SF2 prototype SYPHON.MAP name (0x80072218, unique best
 * opcode-shape twin, ratio 0.988). Own SF3 reconstruction following the SF1 decomp's ParticleDisplayPolyFlat
 * (zm2283145 SF1 project branch claude/sf1-match-main, src/recovered/counterpart_matches.c, SF1 0x8005554C, 884
 * bytes). SF3 differences: particles are a pointer-linked list (group +0 first, particle +0x1C next) and ParticleFree
 * takes the previous particle pointer; size/limit bytes +0x2B/+0x2C, movement mode 7 at +0x34, flags at +8 (1 blink,
 * 0x200 no depth, 0x400 semi-trans, 0x1000000 keep off-screen particles parked at (1024,1024)); the shift global
 * D_8012249C = Lzc(size) - 19; corners use the inline 32-entry cosTable (cos and -cos(a+1024)); the blink colour is
 * 0xFF00 when flag 0x10 of D_80123666 is set; the second-player poly copy (camera2Particle, player2UpdateFlag) and
 * particleUpdatePolyCamera2 in multiplayer. Draws each particle as a flat triangle around its screen position. */
void ParticleDisplayPolyFlat(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfFlatVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb; int32_t xy0, xy1, xy2; } SfFlatPoly;
    extern int32_t D_8012249C;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern uint16_t D_80123666;
    extern int32_t Lzc(int32_t v);
    extern void ParticleTransformWorldToScreen(void *world, SfFlatVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfFlatVec top;
    SfFlatVec screen;
    SfFlatVec center;
    uint8_t *p = *(uint8_t **)group;
    uint8_t *prev;
    uint8_t *next;
    uint8_t *q;
    SfFlatPoly *poly;
    int32_t size = group[0x2B];
    int32_t angle;
    int32_t depth;
    int32_t bias;
    int32_t x, y;
    uint32_t color;

    ParticleTransformWorldToScreen(p, &screen);
    top.x = *(int32_t *)(p + 0);
    prev = 0;
    top.y = *(int32_t *)(p + 4) + size;
    size = screen.y;
    top.z = *(int32_t *)(p + 8);
    ParticleTransformWorldToScreen(&top, &screen);
    size = screen.y - size;
    if (group[0x2C] < size)
        size = group[0x2C];
    D_8012249C = Lzc(size) - 19;
    while (p != 0) {
        angle = *(int16_t *)(p + 0x24);
        next = *(uint8_t **)(p + 0x1C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !ParticleUpdateMovement(group, p)) {
            ParticleFree(group, p, prev);
            p = next;
            continue;
        }
        poly = (SfFlatPoly *)(q + 0x30);
        if (player2UpdateFlag)
            poly = (SfFlatPoly *)(camera2Particle + q[0x29] * 96 + 4);
        poly->rgb = (*(uint32_t *)(q + 0x20) & 0xFFFFFF) | 0x20000000;
        if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + q[0x29]) & 0xF)) {
            color = 0xFFFFFF;
            if (D_80123666 & 0x10)
                color = 0xFF00;
            poly->rgb = color | 0x20000000;
        }
        ParticleTransformWorldToScreen(q, &center);
        if (center.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                ParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = poly->xy2 = 0x4000400;
                prev = p;
            }
        } else {
            if (!(*(uint32_t *)(group + 8) & 0x200)) {
                depth = (center.z >> 2) - (center.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
                if (depth < 0)
                    depth = 0;
                poly->depth = depth;
            }
            x = center.x + (cosTable[(angle >> 7) & 31] >> D_8012249C);
            y = center.y + (-cosTable[((angle + 1024) >> 7) & 31] >> D_8012249C);
            poly->xy0 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2A)) >> 7) & 31] >> D_8012249C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2A) + 1024) >> 7) & 31] >> D_8012249C);
            poly->xy1 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2C)) >> 7) & 31] >> D_8012249C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2C) + 1024) >> 7) & 31] >> D_8012249C);
            poly->xy2 = -(y << 16) + (uint16_t)x;
            if (*(uint32_t *)(group + 8) & 0x400)
                ((uint8_t *)poly)[0xF] |= 2;
            prev = p;
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
        p = next;
    }
}
