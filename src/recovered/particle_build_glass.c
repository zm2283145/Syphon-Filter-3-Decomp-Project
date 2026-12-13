#include <stdint.h>

/* SF3 MAIN 0x80074F1C (716 bytes). ParticleBuildGlass: SF2 prototype SYPHON.MAP name. Builds one glass shard from a centre point, a half-extent and an end point.
 * Positions the shard at the weighted midpoint, derives its three corner offsets (the third one
 * scaled by a random 8..23/8 factor), mirrors X/Z for kind 6, optionally sets up the textured
 * polygon, then stores each corner's angle, length and depth. Field layout is a guess. */
typedef struct { int32_t x, y, z; } GlassVec;

extern int rand(void);
extern int32_t ratan2(int32_t y, int32_t x);
extern int32_t SquareRoot0(int32_t a);
extern void ParticleGlassSetPoly(uint8_t *poly, int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                                 int32_t x2, int32_t y2);

void ParticleBuildGlass(uint8_t *shard, GlassVec *start, GlassVec *delta, GlassVec *end, int32_t kind,
                        int32_t textured)
{
    GlassVec *pos = (GlassVec *)shard;
    int32_t midX, midY, midZ;
    int32_t cx, cy, cz;
    int32_t ax, ay, az;
    int32_t bx, by, bz;
    int32_t tx, ty, tz;
    int32_t r, tmp;

    midX = (start->x + (delta->x >> 1) + end->x) >> 1;
    midY = (start->y + (delta->y >> 1) + end->y) >> 1;
    midZ = (start->z + (delta->z >> 1) + end->z) >> 1;
    pos->x = (start->x + (delta->x >> 1) + midX) >> 1;
    cx = pos->x;
    cy = (start->y + (delta->y >> 1) + midY) >> 1;
    pos->y = cy;
    cz = (start->z + (delta->z >> 1) + midZ) >> 1;
    pos->z = cz;
    ax = start->x - cx;
    az = start->z - cz;
    bx = ax + delta->x;
    bz = az + delta->z;
    ay = start->y - cy;
    by = ay + delta->y;
    r = (rand() & 0xF) + 8;
    tx = ((midX - cx) * r) >> 3;
    tz = ((midZ - cz) * r) >> 3;
    ty = ((midY - cy) * r) >> 3;
    if (kind == 6) {
        tmp = ax; ax = az; az = tmp;
        tmp = bx; bx = bz; bz = tmp;
        tmp = tx; tx = tz; tz = tmp;
        cx = cz;
    }
    if (textured)
        particleGlassTexture(shard + 0x30, cx + ax, cy + ay, cx + bx, cy + by, cx + tx, cy + ty);
    else
        *(int16_t *)(shard + 0x36) = 3;
    *(int16_t *)(shard + 0x58) = ratan2(ay, ax);
    *(int16_t *)(shard + 0x5A) = SquareRoot0(ay * ay + ax * ax);
    *(int16_t *)(shard + 0x5C) = az;
    *(int16_t *)(shard + 0x2A) = ratan2(by, bx);
    *(int16_t *)(shard + 0x5E) = SquareRoot0(by * by + bx * bx);
    *(int16_t *)(shard + 0x60) = bz;
    *(int16_t *)(shard + 0x2C) = ratan2(ty, tx);
    *(int16_t *)(shard + 0x62) = SquareRoot0(ty * ty + tx * tx);
    *(int16_t *)(shard + 0x64) = tz;
    *(int16_t *)(shard + 0x24) = 0;
}
