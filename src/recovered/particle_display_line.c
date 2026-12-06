#include "sf3/recovered.h"

/* SF3 MAIN 0x800775E4 (856 bytes). ParticleDisplayLine: SF2 prototype SYPHON.MAP name (0x80071EC0, unique best opcode-
 * shape twin, ratio 0.981). Own SF3 reconstruction from the retail code, in the form of the SF3
 * ParticleDisplayPolyFlat (pointer-linked particles, ParticleFree with the previous particle, second-player poly
 * copy). Draws each particle as a LINE_G2 from its screen position to the point one velocity step back (y velocity >>
 * 12): head colour from +0x20 (white on the blink tick, or for blink-counter particles (flag 2) while the +0x24
 * counter is zero, with poly +6 set to 0/3), tail colour halved under flag 0x800; off-screen particles are freed or
 * parked at (1024,1024) under flag 0x1000000. In multiplayer the world position is cached as shorts at
 * +0x5C/+0x60/+0x64 for the second view. The xy1 temporary gives retail's register choice for the colour. */
void ParticleDisplayLine(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfLineVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb0; int32_t xy0; uint32_t rgb1; int32_t xy1; } SfLinePoly;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern void ParticleTransformWorldToScreen(void *world, SfLineVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfLineVec s;
    SfLineVec tail;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *next;
    uint8_t *q;
    SfLinePoly *poly;
    int32_t depth;
    int32_t bias;
    uint32_t color;
    uint32_t flags;
    int32_t c2;
    int32_t xy;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x1C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !ParticleUpdateMovement(group, p)) {
            ParticleFree(group, p, prev);
            continue;
        }
        poly = (SfLinePoly *)(q + 0x30);
        if (player2UpdateFlag) {
            poly = (SfLinePoly *)(camera2Particle + q[0x29] * 96 + 4);
            tail.x = *(int16_t *)(q + 0x5C);
            tail.y = *(int16_t *)(q + 0x60);
            tail.z = *(int16_t *)(q + 0x64);
            ParticleTransformWorldToScreen(&tail, &s);
        } else {
            if (gMultiPlayerFlag) {
                *(int16_t *)(q + 0x5C) = *(int32_t *)(q + 0);
                *(int16_t *)(q + 0x60) = *(int32_t *)(q + 4);
                *(int16_t *)(q + 0x64) = *(int32_t *)(q + 8);
            }
            ParticleTransformWorldToScreen(q, &s);
        }
        if (s.z > 0) {
            poly->xy0 = -(s.y << 16) + (uint16_t)s.x;
            depth = (s.z >> 2) - (s.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            if (depth < 0)
                depth = 0;
            poly->depth = depth;
            tail.x = *(int32_t *)(q + 0) - *(int32_t *)(q + 0x10);
            tail.y = *(int32_t *)(q + 4) - (*(int32_t *)(q + 0x14) >> 12);
            tail.z = *(int32_t *)(q + 8) - *(int32_t *)(q + 0x18);
            ParticleTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                color = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                flags = *(uint32_t *)(group + 8);
                if (flags & 1) {
                    if (flags & 2) {
                        if (*(int16_t *)(q + 0x24) == 0) {
                            color = 0xFFFFFF;
                            poly->pad06 = 0;
                        } else {
                            poly->pad06 = 3;
                        }
                        (*(int16_t *)(q + 0x24))--;
                    } else if (!((gSystemTick[0] + q[0x29]) & 0xF)) {
                        color = 0xFFFFFF;
                    }
                }
                xy = -(s.y << 16) + (uint16_t)s.x;
                poly->rgb0 = color | 0x50000000;
                poly->xy1 = xy;
                if (*(uint32_t *)(group + 8) & 0x800) {
                    c2 = *(int32_t *)(q + 0x20) & 0xFFFFFF;
                    c2 &= 0xFEFEFE;
                    poly->rgb1 = c2 >> 1;
                } else
                    poly->rgb1 = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                if (*(uint32_t *)(group + 8) & 0x400)
                    ((uint8_t *)poly)[0xF] |= 2;
                prev = p;
            }
        }
        if (s.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                ParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = 0x4000400;
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
    }
}
