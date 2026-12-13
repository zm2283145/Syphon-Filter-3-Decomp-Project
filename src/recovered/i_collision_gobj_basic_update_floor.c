#include <stdint.h>

/* iCollisionGobjBasicUpdate_Floor: SF2 prototype SYPHON.MAP name (SF2 0x8008E978, same 0x5B0-byte size,
 * immediately before CollisionGobjBasicUpdate_Floor, which calls it). Fresh C (no SF1/SF2 source).
 * Clears the floor-contact flags, measures the penetration of the collision point below the floor
 * height at +0x106 (with overflow guards), pushes the object up, sets the contact flags, registers a
 * landing shake and applies floor bounce/friction (the water case, kind 7, uses the 2/3 rebound),
 * then runs the position/velocity/rotation updates. Field names are guesses. */

typedef struct { int32_t vx, vy, vz, pad; } Vec;

extern Vec mCollisionDetectorOffset;
extern void *memset(void *p, int32_t c, uint32_t n);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern void CollisionGobjRegisterShake(uint8_t *gobj, int32_t *force, int32_t threshold);
extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b);
extern void iCollisionGobjUpdateRotation(uint8_t *gobj);

#define COL(g) (*(uint8_t **)((g) + 0xC))
#define W(p, o) (*(int32_t *)((p) + (o)))
#define H(p, o) (*(int16_t *)((p) + (o)))

void iCollisionGobjBasicUpdate_Floor(uint8_t *gobj)
{
    uint8_t *c = COL(gobj);
    Vec push;
    Vec pos;
    Vec vel;
    Vec acc;
    Vec fric;
    Vec force;
    Vec tmp;
    int32_t k[3];
    int32_t damp;
    uint8_t water;

    push = mCollisionDetectorOffset;
    water = *(uint8_t *)(gobj + 0x26) == 7;
    W(COL(gobj), 0x154) &= ~0x100000;
    W(COL(gobj), 0x154) &= ~2;
    W(COL(gobj), 0x154) &= ~0x40000;
    if (*(uint8_t *)(c + 0x102) == 6) {
        pos.vx = H(c, 0x108);
        pos.vy = H(c, 0x10A);
        pos.vz = H(c, 0x10C);
    } else
        pos = *(Vec *)c;
    {
        int32_t t = H(c, 0x106) / 2 - pos.vy / 2 - W(c, 0x54) / 8192;
        if ((t < 0 ? -t : t) > 0x3FFFFFFE)
            goto end;
    }
    push.vy = (H(c, 0x106) - pos.vy) - W(c, 0x54) / 4096;
    if ((push.vy < 0 ? -push.vy : push.vy) > 0x7FFFE)
        goto end;
    push.vy <<= 12;
    if (push.vy < -0x4CC0)
        goto end;
    if (W(c, 0x54) >= 0 && !water)
        goto end;
    vel.vx = W(COL(gobj), 0x60) + W(COL(gobj), 0x70);
    vel.vy = W(COL(gobj), 0x64) + W(COL(gobj), 0x74);
    vel.vz = W(COL(gobj), 0x68) + W(COL(gobj), 0x78);
    if (vel.vy < 0 || water) {
        W(COL(gobj), 0x154) |= 0x100000;
        W(COL(gobj), 0x154) |= 2;
        W(COL(gobj), 0x154) |= 0x40000;
    }
    if (!water) {
        W(c, 0x50) += push.vx;
        W(c, 0x54) += push.vy;
        W(c, 0x58) += push.vz;
    }
    if (water && push.vy <= 0x4CC0)
        goto end;
    if (!(W(COL(gobj), 0x154) & 2))
        goto end;
    vel = mCollisionDetectorOffset;
    acc = *(Vec *)(c + 0x60);
    fric = *(Vec *)(c + 0x70);
    acc.vx += fric.vx;
    acc.vy += fric.vy;
    acc.vz += fric.vz;
    k[0] = H(c, 0x118);
    damp = H(c, 0x11A);
    memset(&tmp, 0, 16);
    tmp.vx = 0;
    tmp.vy = acc.vy;
    tmp.vz = 0;
    force = tmp;
    CollisionGobjRegisterShake(gobj, &force.vx, 0xCCC0);
    vel.vy = 0;
    if (!water) {
        if (acc.vy < 0)
            vel.vy = -acc.vy;
        if (k[0] != 0 && acc.vy < 0) {
            k[0] = EGSMathFIXMul(acc.vy, -k[0]);
            vel.vy += k[0];
        }
    } else if (k[0] != 0) {
        k[1] = EGSMathFIXMul(push.vy, k[0]);
        vel.vy += k[1];
        k[2] = EGSMathFIXMul(acc.vy + vel.vy, -k[0] * 2 / 3);
        vel.vy += k[2];
    } else if (acc.vy < 0)
        vel.vy = -acc.vy;
    if (damp != 0 && acc.vy < 0) {
        acc.vy = 0;
        fric.vx = EGSMathFIXMul(acc.vx, -damp);
        fric.vy = EGSMathFIXMul(acc.vy, -damp);
        fric.vz = EGSMathFIXMul(acc.vz, -damp);
        vel.vx += fric.vx;
        vel.vy += fric.vy;
        vel.vz += fric.vz;
    }
    W(c, 0x70) += vel.vx;
    W(c, 0x74) += vel.vy;
    W(c, 0x78) += vel.vz;
end:
    MovementGobjUpdatePosition(gobj, 1, 0);
    MovementGobjUpdateVelocity(gobj, 1, 0);
    iCollisionGobjUpdateRotation(gobj);
}
