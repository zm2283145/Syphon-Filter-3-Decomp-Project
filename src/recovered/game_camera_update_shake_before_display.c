#include "sf3/recovered.h"

/* GameCameraUpdateShakeBeforeDisplay (SF3 0x800357D4, 2400 bytes).
 * Ported from SF2 GameCameraUpdateShakeBeforeDisplay (0x80034CB4); SF3 camera offsets +76 (shake list 4988, shake axes 5332-5334,
 * offset vector 5336). SF2's four register hints and two empty asm statements are not needed for SF3: the plain C relinks exactly.
 */
/* Generic element swap (same helper as SF2's recovered header). */
static inline void iCollisionSwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uint32_t)a | (uint32_t)b | size;
    int32_t unit;
    uint32_t count;

    if (align & 1)
        unit = 1;
    else if (align & 2)
        unit = 2;
    else
        unit = 4;
    count = size / unit;
    while (count--) {
        switch (unit) {
        case 4: {
            uint32_t t = *(uint32_t *)a;
            *(uint32_t *)a = *(uint32_t *)b;
            *(uint32_t *)b = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)a;
            *(uint16_t *)a = *(uint16_t *)b;
            *(uint16_t *)b = t;
            break;
        }
        case 1: {
            uint8_t t = *a;
            *a = *b;
            *b = t;
            break;
        }
        }
        a += unit;
        b += unit;
    }
}

/* Accumulate active shakes, attenuate by distance and project onto the horizontal camera axes.
 * The frame matrix and pulse vectors occupy the same temporary storage. */
void GameCameraUpdateShakeBeforeDisplay(uint8_t *camera)
{
    typedef struct {
        int x, y, z, pad;
    } Vec;
    typedef struct {
        short m[3][3];
        int x, y, z;
    } Frame;
    typedef struct {
        uint8_t active;
        int ticks, kind, x, y, z, pad;
        Frame *source;
    } Shake;
    typedef struct Node {
        Shake *data;
        struct Node *prev, *next;
    } Node;
    extern const Vec D_8010C114;
    extern int PlayerGetJoystickFromGameCamera(void *);
    extern int rand(void);
    extern int EGSMath_VectorModulus(int *, int *);
    extern int32_t gExeTick;
    Vec position, sum = D_8010C114, right, forward;
    union {
        Frame mat;
        struct {
            Vec pulse, original;
        } v;
    } scratch;
    Vec origin, delta, distance, original;
    int strength;
    int pad = *(uint8_t *)PlayerGetJoystickFromGameCamera(camera);
    uint8_t vibrate;
    Node *node, *next;
#define mtx scratch.mat.m
#define pulse scratch.v.pulse
#define old scratch.v.original
#define CLAMP_HIGH(v, c)                                                                                   \
    ({                                                                                                     \
        int r = (c);                                                                                       \
        if ((v) < r)                                                                                       \
            r = (v);                                                                                       \
        r;                                                                                                 \
    })
#define CLAMP_LOW(v, c)                                                                                    \
    ({                                                                                                     \
        int r = (c);                                                                                       \
        if ((v) > r)                                                                                       \
            r = (v);                                                                                       \
        r;                                                                                                 \
    })
#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))
#define KEEP(x, y)                                                                                         \
    if (!(x))                                                                                              \
    (x) = SIGN(y)
#define SCALE(dst, src, k)                                                                                 \
    dst.x = EGSMathFIXMul(src.x, k);                                                                       \
    dst.y = EGSMathFIXMul(src.y, k);                                                                       \
    dst.z = EGSMathFIXMul(src.z, k)
    {
        Frame *f = **(Frame ***)camera;
        position.x = f->x;
        position.y = f->y;
        position.z = f->z;
        position.y = -position.y;
    }
    {
        Frame *f = **(Frame ***)camera;
        mtx[0][0] = f->m[0][0];
        mtx[0][1] = -f->m[0][1];
        mtx[0][2] = f->m[0][2];
        mtx[1][0] = -f->m[1][0];
        mtx[1][1] = f->m[1][1];
        mtx[1][2] = -f->m[1][2];
        mtx[2][0] = f->m[2][0];
        mtx[2][1] = -f->m[2][1];
        mtx[2][2] = f->m[2][2];
    }
    right.x = mtx[0][0];
    right.y = mtx[1][0];
    right.z = mtx[2][0];
    vibrate = 0;
    if (right.y) {
        right.y = 0;
        GTEMath_VectorNormal((uint32_t *)&right, (uint32_t *)&right);
    }
    forward.x = -right.z;
    forward.y = 0;
    forward.z = right.x;
    for (node = *(Node **)(camera + 4988); node; node = next) {
        Shake *s = node->data;
        next = node->next;
        if (s->kind != 3)
            vibrate = 1;
        if (!s->ticks) {
            int factor = s->kind == 2 ? 0 : 3481;
            SCALE((*s), (*s), factor);
        }
        pulse.x = (int8_t)camera[5332] * s->x * (rand() % 4096);
        pulse.y = (int8_t)camera[5333] * s->y * 4096;
        pulse.z = (int8_t)camera[5334] * s->z * (rand() % 4096);
        old = pulse;
        if (s->source) {
            int d;
            Frame *f = s->source;
            int px = position.x;
            int py = position.y;
            int ax;
            int dx;
            origin.x = f->x;
            dx = origin.x - px;
            origin.y = f->y;
            ax = abs(dx);
            distance.x = ax;
            origin.z = f->z;
            origin.y = -origin.y;
            delta.y = origin.y - py;
            delta.x = dx;
            distance.y = abs(delta.y);
            delta.z = origin.z - position.z;
            distance.z = abs(delta.z);
            if (distance.x < distance.y)
                iCollisionSwap(&distance.x, &distance.y, 4);
            if (distance.x < distance.z)
                iCollisionSwap(&distance.x, &distance.z, 4);
            d = distance.x + ((distance.y + distance.z) >> 2) + 256;
            SCALE(pulse, pulse, 4096 - CLAMP_HIGH(d, 4096));
        }
        KEEP(pulse.x, old.x);
        KEEP(pulse.y, old.y);
        KEEP(pulse.z, old.z);
        sum.x += pulse.x;
        sum.y += pulse.y;
        sum.z += pulse.z;
        if (s->ticks > 0)
            --s->ticks;
        if (!s->ticks && !s->x && !s->y && !s->z) {
            s->active = 0;
            EGSListRemove((SfAddress *)(camera + 4988), (SfListNode *)node);
        }
    }
    SCALE(old, right, sum.x);
    SCALE(delta, forward, sum.z);
    distance.x = old.x + delta.x;
    distance.y = old.y + delta.y;
    distance.z = old.z + delta.z;
    distance.y = sum.y;
    original = distance;
    distance.x /= 2;
    distance.y /= 2;
    distance.z /= 2;
    distance.x /= 4096;
    distance.y /= 4096;
    distance.z /= 4096;
    if (gExeTick & 1) {
        KEEP(distance.x, original.x);
    } else {
        KEEP(distance.z, original.z);
    }
    KEEP(distance.y, original.y);
    *(Vec *)(camera + 5336) = distance;
    sum.x /= 2;
    sum.y /= 2;
    sum.z /= 2;
    if (vibrate) {
        int capped;
        EGSMath_VectorModulus(&sum.x, &strength);
        strength = SquareRoot12(strength);
        strength = EGSMathFIXMul(strength, 53);
        capped = CLAMP_HIGH(strength, 255);
        strength = CLAMP_LOW(capped, 56);
        EGSDeviceControllerVibrate(1, pad | 0x10000, (uint8_t)strength, 1);
    }
    camera[5332] = -camera[5332];
    camera[5333] = -camera[5333];
    camera[5334] = -camera[5334];
#undef mtx
#undef pulse
#undef old
#undef CLAMP_HIGH
#undef CLAMP_LOW
#undef SIGN
#undef KEEP
#undef SCALE
}
