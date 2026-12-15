#include "sf3/path_update.h"

/* SF3 MAIN 0x80094670 (792 bytes). Unnamed in the SF2 prototype map. Fresh C from the SF3 disassembly: updates a
 * segment against its owner's surface plane (vector helpers at 0x800F3E18, 0x80010B14, 0x80027D88, 0x800231BC).
 * Whole function rebuilds byte-exact. */
typedef SfPathVector VECTOR;
typedef struct { VECTOR pt; VECTOR n; } Plane;
typedef struct { uint8_t pad[0x78]; Plane pl; } Surf;
typedef struct PathOwner { uint8_t pad[0x158]; Surf *surf; } Owner;
typedef struct PathSegment {
    uint8_t pad[0x40];
    uint32_t f0 : 1;
    uint32_t hit : 1;
    uint32_t f2 : 4;
    uint32_t moving : 1;
    uint32_t f7 : 25;
    VECTOR a;
    VECTOR b;
    int32_t len;
    VECTOR dir;
    uint8_t pad78[0x174 - 0x78];
    uint8_t box[4];
} Seg;

#define setVector(v, _x, _y, _z) (v)->vx = _x, (v)->vy = _y, (v)->vz = _z

extern VECTOR D_8010D770;

void func_800F3E18(VECTOR *a, VECTOR *b, VECTOR *out);
void func_80010B14(VECTOR *in, VECTOR *out);
void func_80027D88(VECTOR *a, VECTOR *b, int32_t *out);
void func_800231BC(VECTOR *v, int32_t *out);
int32_t func_80010698(int32_t a, int32_t b);
int32_t func_800B2048(VECTOR *n, void *box);

void sf_func_80094670(void *unused, Owner *owner, Seg *seg, uint8_t test, VECTOR *ref)
{
    VECTOR a;
    VECTOR b;
    Plane pl;
    VECTOR dir;
    VECTOR d;
    VECTOR t;
    int32_t da;
    int32_t db;
    int32_t y;
    int32_t len;
    Surf *s;

    a = seg->a;
    b = seg->b;
    d.vx = (int32_t)((uint32_t)b.vx - a.vx);
    d.vy = (int32_t)((uint32_t)b.vy - a.vy);
    d.vz = (int32_t)((uint32_t)b.vz - a.vz);
    if (d.vx == 0 && d.vz == 0) {
        pl.n.vy = 0x1000;
        pl.n.vx = 0;
        pl.n.vz = 0;
        pl.pt.vx = a.vx;
        y = a.vy;
        if (b.vy < y)
            y = b.vy;
        pl.pt.vy = y;
        pl.pt.vz = a.vz;
    } else {
        t.vx = d.vz;
        t.vy = 0;
        t.vz = (int32_t)(0u - (uint32_t)d.vx);
        func_800F3E18(&d, &t, &pl.n);
        func_80010B14(&pl.n, &pl.n);
        func_80027D88(&a, ref, &da);
        func_80027D88(&b, ref, &db);
        if (da <= db)
            pl.pt = a;
        else
            pl.pt = b;
    }
    dir.vx = d.vx;
    dir.vy = 0;
    dir.vz = d.vz;
    func_800231BC(&dir, &len);
    if (len != 0) {
        setVector(&dir, func_80010698(dir.vx, len), dir.vy, func_80010698(dir.vz, len));
    } else {
        dir.vx = 0;
        dir.vy = 0;
        dir.vz = 0;
    }
    s = owner->surf;
    len = (int32_t)((uint32_t)len << 12);
    s->pl = pl;
    seg->len = len;
    seg->dir = dir;
    seg->moving = 0;
    if (test) {
        VECTOR up;

        up = D_8010D770;
        seg->hit = func_800B2048(pl.n.vy >= 0xB50 ? &pl.n : &up, seg->box);
    }
}
