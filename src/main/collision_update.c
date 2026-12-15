/* SF3 unit: i_collision_gobj_update_rotation | iCollisionGobjUpdateRotation */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80093E54 (1308 bytes). iCollisionGobjUpdateRotation: SF2 prototype SYPHON.MAP name
 * (SF2 0x8008CA74). Fresh C from the SF3 disassembly; no SF1/SF2 source exists.
 * Note: the nested auto inline helper iPositive (the SF1 nested-helper technique) is passed isNine as its
 * lower bound. On that path isNine is always 0, so the helper is exactly v > 0 ? v : 0. Retail compares against
 * the register holding isNine rather than $zero, and only this spelling reproduces that, so treat it as a
 * documented register-steering construct. Whole function rebuilds byte-exact against SF3 retail; copilot
 * sweep round 16. */

void iCollisionGobjUpdateRotation(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern const Vec mCollisionDetectorOffset;
    extern void PhysicsGobjTriggerRotation(uint8_t *gobj, int32_t *a, int32_t *b, int32_t scale);
    Vec vec;
    Vec move;
    Vec dir;
    Mat m;
    uint8_t *cw;
    int32_t k;
    int32_t t;
    int32_t scale;
    uint8_t type;
    uint8_t isSeven;
    uint8_t isNine;

    auto inline int32_t iPositive(int32_t v, int32_t lo) { return v > lo ? v : 0; }

    type = gobj[38];
    if (type == 1 || type == 2) {
        vec = *(Vec *)(*(uint8_t **)(gobj + 12) + 0xA0);
        vec.x = 0;
        vec.z = 0;
        vec.y = -vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += vec.x;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += vec.z;
        return;
    }
    cw = *(uint8_t **)(gobj + 12);
    if (!(*(int32_t *)(cw + 0x154) & 2))
        return;
    isSeven = type == 7;
    isNine = type == 9;
    if (!isSeven) {
        if (!isNine) {
            vec.x = *(int32_t *)(cw + 0xE0) + *(int32_t *)(cw + 0xF0);
            vec.y = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE4) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4);
            vec.z = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE8) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8);
            move = vec;
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11E);
            if (k != 0x1000) {
                if (k != 0) {
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x = 0;
                    move.y = 0;
                    move.z = 0;
                }
            }
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11C);
            if (k != 0) {
                if (k != 0x1000) {
                    k += 0x1000;
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x *= 2;
                    move.y *= 2;
                    move.z *= 2;
                }
            }
            move.x = -move.x;
            move.y = -move.y;
            move.z = -move.z;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += move.x;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += move.y;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += move.z;
        }
    } else if (!isNine) {
        int16_t *src = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
        dir = mCollisionDetectorOffset;
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][0];
        vec.y = m.m[1][0];
        vec.z = m.m[2][0];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x23D;
        if (vec.y >= 0xFA) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x23D, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][2];
        vec.y = m.m[1][2];
        vec.z = m.m[2][2];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x28F;
        if (vec.y >= 0xB3) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x28F, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        PhysicsGobjDampenRotation(gobj, 0x399);
    }
}

/* SF3 unit: collision_low_ceiling_set | CollisionGobjSetLowCeilingBox */
#include "sf3/recovered.h"

typedef struct SfLowCeilingBox72 {
    uint32_t word[18];
} SfLowCeilingBox72;

void CollisionGobjSetLowCeilingBox(SfAddress gobj, SfLowCeilingBox72 *box)
{
    SfAddress collision = *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0xcu) + 0x160u);

    *(SfLowCeilingBox72 *)(uintptr_t)(collision + 0x160u) = *box;
}

/* SF3 unit: collision_low_ceiling_box | iCollisionGobjGetLowCeilingBox */
#include "sf3/recovered.h"

void iCollisionGobjGetLowCeilingBox(void *gobj, void **out)
{
    uint8_t *model = *(uint8_t **)((uint8_t *)gobj + 12);
    uint8_t *box = *(uint8_t **)(model + 0x160);
    *out = box + 0x160;
}

/* SF3 unit: collision_gobj_handle_low_ceiling | iCollisionGobjHandleLowCeiling */
#include "sf3/recovered.h"

/* iCollisionGobjHandleLowCeiling: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x80091B9C); symbols relocated to SF3 addresses. */

void iCollisionGobjHandleLowCeiling(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } LcVector;
    typedef struct {
        uint8_t pad_00[0x40];
        int32_t position[3];
        uint8_t pad_4c[4];
        int32_t velocity[3];
        uint8_t pad_5c[0xF8];
        uint32_t flags_154;
    } LcCollision;
    typedef struct {
        uint8_t pad_00[4];
        LcVector origin;
        uint8_t pad_14[0xC];
        int16_t normal[3];
        uint8_t pad_26[0x16];
        int32_t height_3c;
    } LcBox;
    LcVector point;
    LcVector normal;
    LcVector origin;
    LcVector delta;
    LcVector push;
    LcVector step;
    LcBox *box;
    int32_t dist;
    int32_t half;

    if (!(((LcCollision *)*(uint8_t **)(gobj + 0xC))->flags_154 & 0x10000000)) return;
    if ((*(uint8_t **)(gobj + 0x10))[0xC] == 9) return;
    step.vx = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[0] / 4096;
    step.vy = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[1] / 4096;
    step.vz = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[2] / 4096;
    point.vx = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->position[0] + step.vx;
    point.vy = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->position[1] + step.vy;
    point.vz = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->position[2] + step.vz;
    iCollisionGobjGetLowCeilingBox(gobj, (void **)&box);
    normal.vx = box->normal[0];
    normal.vy = box->normal[1];
    normal.vz = box->normal[2];
    origin = box->origin;
    half = box->height_3c / 2;
    delta.vx = point.vx - origin.vx;
    delta.vy = point.vy - origin.vy;
    delta.vz = point.vz - origin.vz;
    { int32_t *dp = &dist; *dp = delta.vx * normal.vx + delta.vy * normal.vy + delta.vz * normal.vz; }
    if (dist < 0) {
        normal.vx = -normal.vx;
        normal.vy = -normal.vy;
        normal.vz = -normal.vz;
        dist = -dist;
    }
    half -= 19;
    if (dist < half << 12) {
        push.vx = normal.vx * (half / 2);
        push.vy = normal.vy * (half / 2);
        push.vz = normal.vz * (half / 2);
        ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[0] += push.vx;
        ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[1] += push.vy;
        ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[2] += push.vz;
    }
}

/* SF3 unit: sf3_segment_plane_update | sf_func_80094670 */
#include "sf3/main_names.h"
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

void iCollisionGobjBasicUpdate_PathLegUpdate(void *unused, Owner *owner, Seg *seg, uint8_t test, VECTOR *ref)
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

/* SF3 unit: i_collision_gobj_basic_update_path_physics | iCollisionGobjBasicUpdate_PathPhysics */
/* SF3 MAIN 0x80094988 (1484 bytes). iCollisionGobjBasicUpdate_PathPhysics: ported from the SF2 round 27 exact C
 * (Syphon-Filter-2-Decomp-Project 6c20bdf8, SF2 0x80092144); the SF3 routine has the same instruction shape and only
 * relocates the zero-vector global (0x8010D760) and EGSGeometry_VectorAlignAlongPlane. Camera-relative push vector:
 * right/forward axes from the camera matrix scaled by the stick input, projected onto the ground plane, plus the
 * 0xCCCC/0x19998 push strength. The first scaled component is stored through an int pointer to the vector (a plain
 * C type pun); that non-struct store is what lets retail schedule it after the following in->vx reload. */
#include "sf3/path_update.h"

typedef struct { int32_t x, y, z, pad; } SfP2Vec;
typedef struct { SfP2Vec p; SfP2Vec n; } SfP2Plane;

void iCollisionGobjBasicUpdate_PathPhysics(uint8_t *obj, uint8_t *ctl, uint8_t *st, SfPathVector *in)
{
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;

        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bits[word] & mask;
    }
    auto inline void iDot(SfP2Vec *v, SfP2Vec *w, int32_t *out)
    {
        *out = EGSMathFIXMul(v->x, w->x) + EGSMathFIXMul(v->y, w->y) + EGSMathFIXMul(v->z, w->z);
    }
    extern SfP2Vec sf_pathPhysicsBias_8010D760;
    extern void EGSGeometry_VectorAlignAlongPlane(SfP2Vec *v, SfP2Vec *n, SfP2Vec *out);
    SfP2Plane pl;
    SfP2Vec acc;
    SfP2Vec t;
    SfP2Vec right;
    SfP2Vec fwd;
    SfP2Vec u;
    uint8_t *p;
    int16_t *m;
    int32_t d;
    int32_t e;
    int32_t k;
    int32_t sx;
    int32_t sz;

    if (!(*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 2)) {
        goto end;
    }
    acc = sf_pathPhysicsBias_8010D760;
    pl = *(SfP2Plane *)(*(uint8_t **)(ctl + 344) + 120);
    if (*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 0x40000) {
        in->vz -= *(int32_t *)(st + 236);
        in->vy -= *(int32_t *)(st + 240);
        m = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
        right.x = m[2];
        right.y = m[5];
        right.z = m[8];
        right.y = -right.y;
        fwd.y = 0;
        fwd.z = -right.x;
        fwd.x = right.z;
        if (in->vx != 0) {
            *(int32_t *)&t = EGSMathFIXMul(fwd.x, in->vx);
            t.y = EGSMathFIXMul(fwd.y, in->vx);
            t.z = EGSMathFIXMul(fwd.z, in->vx);
            acc.x += t.x;
            acc.y += t.y;
            acc.z += t.z;
        }
        if (in->vz != 0) {
            *(int32_t *)&t = EGSMathFIXMul(right.x, in->vz);
            t.y = EGSMathFIXMul(right.y, in->vz);
            t.z = EGSMathFIXMul(right.z, in->vz);
            acc.x += t.x;
            acc.y += t.y;
            acc.z += t.z;
        }
        if (pl.n.y >= 2896) {
            iDot(&acc, &pl.n, &e);
            u.x = EGSMathFIXMul(pl.n.x, e);
            u.y = EGSMathFIXMul(pl.n.y, e);
            u.z = EGSMathFIXMul(pl.n.z, e);
            acc.x -= u.x;
            acc.y -= u.y;
            acc.z -= u.z;
        } else {
            EGSGeometry_VectorAlignAlongPlane(&acc, &pl.n, &acc);
        }
        acc.y += in->vy;
    }
    fwd = *(SfP2Vec *)(ctl + 96);
    acc.x += fwd.x;
    acc.y += fwd.y;
    acc.z += fwd.z;
    u = *(SfP2Vec *)(ctl + 112);
    acc.x += u.x;
    acc.y += u.y;
    acc.z += u.z;
    iDot(&acc, &pl.n, &d);
    if (d >= 0) {
        goto end;
    }
    if (*(int32_t *)(st + 240) == 0) {
        if (*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 0x40000) {
            p = *(uint8_t **)(obj + 16);
            if (p[12] == 2 && iBitArrayTestBits((uint32_t *)p, 1) && iBitArrayTestBits((uint32_t *)p, 19)) {
                k = 0x19998;
            } else {
                k = 0xCCCC;
            }
            fwd.x = EGSMathFIXMul(pl.n.x, k);
            fwd.y = EGSMathFIXMul(pl.n.y, k);
            fwd.z = EGSMathFIXMul(pl.n.z, k);
            acc.x += fwd.x;
            acc.y += fwd.y;
            acc.z += fwd.z;
        } else {
            acc.x = EGSMathFIXMul(pl.n.x, d + 0xCCCC);
            acc.y = EGSMathFIXMul(pl.n.y, d + 0xCCCC);
            acc.z = EGSMathFIXMul(pl.n.z, d + 0xCCCC);
        }
    }
    acc.x = -acc.x;
    acc.y = -acc.y;
    acc.z = -acc.z;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 112) += acc.x;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 116) += acc.y;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 120) += acc.z;
end:
    *(int32_t *)(st + 236) = 0;
    *(int32_t *)(st + 240) = 0;
}

/* SF3 unit: collision_gobj_path_movement | iCollisionGobjBasicUpdate_PathMovement */
#include "sf3/recovered.h"

/* iCollisionGobjBasicUpdate_PathMovement: SYPHON.MAP name by position (SF2 prototype 0x8008DB58, same 1040-byte size). */

/* iCollisionGobjBasicUpdate_PathMovement (SYPHON.MAP name by position: SF2 prototype 0x8008DB58, same 1040-byte size,
 * same EGSMathFIXMul pattern). Clears the gobj's path contact flags, then (when active) measures the collision
 * position against the current path leg plane (end point and normal kept in the work block at +0x78/+0x88): the
 * distance goes to *dist; when it is under 19649 the gobj is pushed back along the normal, flagged as touching
 * (0x100000 | 2) and as standing (0x40000) or sliding (0x1000000) by the normal's slope, and a gobj facing into the
 * leg is also marked standing. Field names are authored. */

typedef struct SfPmVec { int32_t x, y, z, pad; } SfPmVec;
typedef struct SfPmCollision {
    uint8_t pad_000[80];
    SfPmVec pos_50;
    uint8_t pad_060[244];
    uint32_t flags_154;
    uint8_t *work_158;
} SfPmCollision;
typedef struct SfPmInfo { uint8_t pad_00[8]; int16_t speed_08; } SfPmInfo;
typedef struct SfPmGobj {
    uint8_t pad_00[8];
    uint8_t *model_08;
    SfPmCollision *collision_0c;
    uint8_t pad_10[8];
    SfPmInfo *info_18;
} SfPmGobj;

extern SfPmVec mCollisionDetectorOffset;

void iCollisionGobjBasicUpdate_PathMovement(SfPmGobj *gobj, SfPmCollision *coll, uint8_t active, int32_t *point,
                                            int32_t *dist)
{
    SfPmVec end;
    SfPmVec normal;
    SfPmVec pos;
    SfPmVec move;
    SfPmVec delta;
    int32_t plane[2];
    SfPmVec axis;
    int32_t facing[2];
    uint32_t flags;
    uint8_t wasStanding;
    uint8_t wasTouching;
    int32_t d;

    flags = gobj->collision_0c->flags_154;
    gobj->collision_0c->flags_154 = flags & ~0x100000;
    gobj->collision_0c->flags_154 &= ~0x80;
    gobj->collision_0c->flags_154 &= ~2;
    gobj->collision_0c->flags_154 &= ~0x40000;
    gobj->collision_0c->flags_154 &= ~0x1000000;
    wasStanding = (flags >> 18) & 1;
    wasTouching = (flags >> 1) & 1;
    if (active) {
    uint8_t *work;

    move = mCollisionDetectorOffset;
    work = coll->work_158;
    end = *(SfPmVec *)(work + 120);
    normal = *(SfPmVec *)(work + 136);
    pos = gobj->collision_0c->pos_50;
    delta.x = point[0] - end.x;
    delta.y = point[1] - end.y;
    delta.z = point[2] - end.z;
    delta.x <<= 12;
    delta.y <<= 12;
    delta.z <<= 12;
    delta.x += pos.x;
    delta.y += pos.y;
    delta.z += pos.z;
    *dist = EGSMathFIXMul(delta.x, normal.x) + EGSMathFIXMul(delta.y, normal.y) + EGSMathFIXMul(delta.z, normal.z);
    if (*dist < 19649) {
        d = -(EGSMathFIXMul(pos.x, normal.x) + EGSMathFIXMul(pos.y, normal.y) + EGSMathFIXMul(pos.z, normal.z));
        gobj->collision_0c->flags_154 |= 0x100000;
        gobj->collision_0c->flags_154 |= 2;
        plane[0] = d;
        if (normal.y >= 2896) {
            gobj->collision_0c->flags_154 |= 0x40000;
        } else {
            gobj->collision_0c->flags_154 |= 0x1000000;
        }
        move.x = EGSMathFIXMul(normal.x, -*dist);
        move.y = EGSMathFIXMul(normal.y, -*dist);
        move.z = EGSMathFIXMul(normal.z, -*dist);
        if (!(gobj->collision_0c->flags_154 & 0x40000) && (wasStanding || !wasTouching) && gobj->info_18->speed_08 > 0) {
            int16_t *m = *(int16_t **)(gobj->model_08 + 12);

            axis.x = m[2];
            axis.y = m[5];
            axis.z = m[8];
            axis.y = -axis.y;
            facing[0] = axis.x * normal.x + axis.z * normal.z;
            if (facing[0] < 0) {
                gobj->collision_0c->flags_154 |= 0x40000;
            }
        }
    }
    gobj->collision_0c->pos_50.x += move.x;
    gobj->collision_0c->pos_50.y += move.y;
    gobj->collision_0c->pos_50.z += move.z;
    } else {
        *dist = 0x7FFFFFFF;
    }
}
/* SF3 unit: collision_gobj_path_collision | iCollisionGobjBasicUpdate_PathCollision */
#include "sf3/recovered.h"

/* iCollisionGobjBasicUpdate_PathCollision: SYPHON.MAP name by position (SF2 prototype, same 1212-byte size, three EGSMathFIXMul calls). */

/* iCollisionGobjBasicUpdate_PathCollision (SYPHON.MAP name by position: SF2 prototype, same 1212-byte size and three
 * EGSMathFIXMul calls). Keeps a gobj on a path leg (end points at +0x44/+0x54, length at +0x64, unit direction at
 * +0x68): projects the collision position onto the leg and pushes it back inside the leg's ends or towards the leg
 * line when it strays sideways; past an end on steep ground the leg and the gobj are flagged as standing. The push is
 * damped to 3/4 unless the leg's 0x80 flag (cleared on exit) asks for the full push. Field names are authored. */

typedef struct SfPcVec { int32_t x, y, z, pad; } SfPcVec;
typedef struct SfPcLeg {
    uint8_t pad_00[64];
    uint32_t flags_40;
    SfPcVec a_44;
    SfPcVec b_54;
    int32_t length_64;
    SfPcVec dir_68;
} SfPcLeg;
typedef struct SfPcCollision {
    uint8_t pad_000[80];
    SfPcVec pos_50;
    uint8_t pad_060[244];
    uint32_t flags_154;
    uint8_t *work_158;
} SfPcCollision;
typedef struct SfPcGobj {
    uint8_t pad_00[12];
    SfPcCollision *collision_0c;
} SfPcGobj;

extern SfPcVec mCollisionDetectorOffset;

void iCollisionGobjBasicUpdate_PathCollision(SfPcGobj *gobj, SfPcCollision *coll, SfPcLeg *leg, int32_t *point)
{
    SfPcVec a;
    SfPcVec b;
    SfPcVec dir;
    SfPcVec end;
    SfPcVec normal;
    SfPcVec move;
    SfPcVec pos;
    SfPcVec p;
    SfPcVec rel;
    SfPcVec perp;
    int32_t dot[2];
    int32_t length;
    uint8_t *work;

    length = leg->length_64;
    dir = leg->dir_68;
    a = leg->a_44;
    b = leg->b_54;
    work = coll->work_158;
    end = *(SfPcVec *)(work + 120);
    normal = *(SfPcVec *)(work + 136);
    if (length != 0 || a.y == b.y) {
        move = mCollisionDetectorOffset;
        pos = gobj->collision_0c->pos_50;
        pos.x /= 4096;
        pos.y /= 4096;
        pos.z /= 4096;
        p.x = point[0] + pos.x;
        p.y = point[1] + pos.y;
        p.z = point[2] + pos.z;
        rel.x = p.x - a.x;
        rel.y = p.y - a.y;
        rel.z = p.z - a.z;
        if (a.x != b.x || a.y != b.y || a.z != b.z) {

            dot[0] = rel.x * dir.x + rel.z * dir.z;
            if (dot[0] <= 0) {
                if (dot[0] < -3) {
                    move.x = -(rel.x << 12);
                    move.z = -(rel.z << 12);
                    move.y = -((rel.y & (rel.y >> 31)) << 12);
                }
                if (normal.y < 2896 && a.y <= b.y) {
                    leg->flags_40 |= 4;
                    gobj->collision_0c->flags_154 |= 0x40000;
                }
            } else if (dot[0] >= length) {

                if (length + 3 < dot[0]) {
                    int32_t up;
                    int32_t mask;

                    move.x = (b.x - p.x) << 12;
                    up = b.y - p.y;
                    mask = -(up > 0);
                    move.y = (up & mask) << 12;
                    move.z = (b.z - p.z) << 12;
                }
                if (normal.y < 2896 && b.y <= a.y) {
                    leg->flags_40 |= 4;
                    gobj->collision_0c->flags_154 |= 0x40000;
                }
            } else {
                int32_t across;

                perp.x = dir.z;
                perp.y = 0;
                perp.z = -dir.x;
                {
                    int32_t v = rel.x * perp.x + rel.z * perp.z;

                    across = __builtin_abs(v);
                    dot[1] = v;
                }
                if (across >= 26209) {
                    move.x = EGSMathFIXMul(perp.x, -dot[1]);
                    move.y = EGSMathFIXMul(perp.y, -dot[1]);
                    move.z = EGSMathFIXMul(perp.z, -dot[1]);
                }
            }
        } else {
            move.x = -(rel.x << 12);
            move.y = 0;
            move.z = -(rel.z << 12);
        }
        if (!(leg->flags_40 & 0x80)) {
            move.x *= 3;
            move.y *= 3;
            move.z *= 3;
            move.x /= 4;
            move.y /= 4;
            move.z /= 4;
        }
        gobj->collision_0c->pos_50.x += move.x;
        gobj->collision_0c->pos_50.y += move.y;
        gobj->collision_0c->pos_50.z += move.z;
    }
    leg->flags_40 &= ~0x80;
}
/* SF3 unit: collision_gobj_path_update | iCollisionGobjBasicUpdate_Path */
#include "sf3/recovered.h"
#include "sf3/movement_position.h"
#include "sf3/path_update.h"

/* iCollisionGobjBasicUpdate_Path: SYPHON.MAP name by position (SF2 prototype 0x8008E424, same 912-byte size). */

/* iCollisionGobjBasicUpdate_Path (SYPHON.MAP name by position: SF2 prototype 0x8008E424, same 912-byte size; it sits
 * between iCollisionGobjBasicUpdate_PathCollision and CollisionGobjBasicUpdate_PathHuman). One path-collision step:
 * refreshes the leg when flagged (0x40), runs the path physics, velocity, plane movement and (for type-3 gobjs) leg
 * collision, moves the gobj, stores the leg height under the gobj at coll+0x106 (clamped to -32767) and, when asked,
 * the projection translation and the low end of a steep leg, then updates the fall state, airborne state and rotation.
 * Field names are authored. */

typedef struct SfPuVec { int32_t x, y, z, pad; } SfPuVec;
typedef struct SfPuLeg {
    uint8_t pad_00[64];
    uint32_t flags_40;
    SfPuVec a_44;
    SfPuVec b_54;
    uint8_t pad_64[296];
    int32_t floor_18c;
} SfPuLeg;
typedef struct SfPuCollision {
    SfPuVec pos_00;
    uint8_t pad_010[242];
    uint8_t type_102;
    uint8_t pad_103[3];
    int16_t floor_106;
    uint8_t pad_108[76];
    SfPuLeg *work_154_unused;
    uint8_t *work_158;
    uint8_t pad_15c[40];
    int32_t busy_184;
} SfPuCollision;
typedef struct SfPuGobj {
    uint8_t pad_00[12];
    SfPuCollision *collision_0c;
} SfPuGobj;

struct PathOwner;
struct PathSegment;
struct SfPmGobj;
struct SfPmCollision;
struct SfPcGobj;
struct SfPcCollision;
struct SfPcLeg;
extern void iCollisionGobjBasicUpdate_PathLegUpdate(void *, struct PathOwner *, struct PathSegment *, uint8_t, SfPathVector *);
extern void iCollisionGobjBasicUpdate_PathPhysics(uint8_t *, uint8_t *, uint8_t *, struct SfPathVector *);
extern void MovementGobjUpdateVelocity(char *gobj, uint8_t a, uint8_t b);
extern void iCollisionGobjBasicUpdate_PathMovement(struct SfPmGobj *, struct SfPmCollision *, uint8_t, int32_t *, int32_t *);
extern void iCollisionGobjBasicUpdate_PathCollision(struct SfPcGobj *, struct SfPcCollision *, struct SfPcLeg *, int32_t *);
extern int32_t iCollisionGobjUpdateFallState(uint8_t *gobj);
extern void iCollisionGobjBasicUpdateInAir(uint8_t *gobj, int32_t dist);
extern void iCollisionGobjUpdateRotation(uint8_t *gobj);

void iCollisionGobjBasicUpdate_Path(struct SfPuGobj *gobj, struct SfPuCollision *coll,
                                    SfPathVector *point, SfPathVector *motion, uint8_t project)
{
    int32_t dist;
    uint8_t active;
    uint8_t type;
    SfPuLeg *leg;
    int32_t y;

    type = gobj->collision_0c->type_102;
    active = 0;
    if (gobj->collision_0c->busy_184 == 0)
        active = type != 0;
    leg = (SfPuLeg *)coll->work_158;
    if (leg->flags_40 & 0x40)
        iCollisionGobjBasicUpdate_PathLegUpdate(gobj, (struct PathOwner *)coll, (struct PathSegment *)leg,
                                                active, point);
    iCollisionGobjBasicUpdate_PathPhysics((uint8_t *)gobj, (uint8_t *)coll, (uint8_t *)leg, motion);
    MovementGobjUpdateVelocity((char *)gobj, 1, 0);
    iCollisionGobjBasicUpdate_PathMovement((struct SfPmGobj *)gobj, (struct SfPmCollision *)coll, active, &point->vx, &dist);
    leg->flags_40 &= ~4;
    if (active && type == 3)
        iCollisionGobjBasicUpdate_PathCollision((struct SfPcGobj *)gobj, (struct SfPcCollision *)coll,
                                                (struct SfPcLeg *)leg, &point->vx);
    MovementGobjUpdatePosition((uint8_t *)gobj, 1, 0);
    {
    SfPuVec a;
    SfPuVec b;
    SfPuVec end;
    SfPuVec normal;
    SfPuVec pos;
    SfPuVec delta;
    uint8_t *work;

    a = leg->a_44;
    b = leg->b_54;
    work = coll->work_158;
    end = *(SfPuVec *)(work + 120);
    (void)end; /* Retail copies the endpoint but uses only the normal below. */
    normal = *(SfPuVec *)(work + 136);
    pos = gobj->collision_0c->pos_00;
    delta.x = (int32_t)((uint32_t)b.x - a.x);
    delta.y = (int32_t)((uint32_t)b.y - a.y);
    delta.z = (int32_t)((uint32_t)b.z - a.z);
    if (delta.x == 0 && delta.z == 0) {
        y = a.y;
        if (b.y < y)
            y = b.y;
    } else {
        if (__builtin_abs(delta.x) > __builtin_abs(delta.z))
            y = (int32_t)((uint32_t)a.y + (int32_t)(delta.y * ((uint32_t)pos.x - a.x)) / delta.x);
        else
            y = (int32_t)((uint32_t)a.y + (int32_t)(delta.y * ((uint32_t)pos.z - a.z)) / delta.z);
    }
    if (y < -32767)
        y = -32767;
    gobj->collision_0c->floor_106 = y;
    if (project) {
        ShadowCalculateProjectionMatrixTranslation((uint8_t *)gobj, (uint8_t *)leg + 372);
        if (normal.y < 2896) {
            y = a.y;
            if (b.y < y)
                y = b.y;
            leg->floor_18c = y;
        }
    }
    }
    iCollisionGobjUpdateFallState((uint8_t *)gobj);
    iCollisionGobjBasicUpdateInAir((uint8_t *)gobj, dist);
    iCollisionGobjUpdateRotation((uint8_t *)gobj);
}
/* SF3 unit: collision_gobj_basic_update_path_human | CollisionGobjBasicUpdate_PathHuman */
#include "sf3/recovered.h"
#include "sf3/path_update.h"

/* CollisionGobjBasicUpdate_PathHuman: name from the SF2 prototype SYPHON.MAP (same 328-byte size and call pattern as SF2 0x8008E7B4); path update for humans using the CAS hip motion (or the bounding-box height when there is none). */

/* Names from the SF2 prototype SYPHON.MAP (same 328-byte size and call pattern as SF2 0x8008E7B4).
   iCollisionPathZeroVector is a GUESSED name for the all-zero 16-byte constant at 0x8010D760. */
typedef struct SfPathVector3 {
    int32_t vx, vy, vz;
} SfPathVector3;

extern uint8_t *CASGetHipMotion(int32_t id);

void CollisionGobjBasicUpdate_PathHuman(uint8_t *gobj)
{
    SfPathVector position;
    SfPathVector motion;
    uint8_t *frame;
    int8_t *hip;

    motion = iCollisionPathZeroVector;
    frame = *(uint8_t **)(gobj + 0x0c);
    position = *(SfPathVector *)frame;
    hip = (int8_t *)CASGetHipMotion(*(int16_t *)(gobj + 2));
    if (hip) {
        motion.vz -= hip[2] * 4096;
        motion.vx -= hip[0] * 4096;
        position.vy = (int32_t)((uint32_t)position.vy - hip[1]);
    } else {
        SfPathVector offset;
        SfPathVector3 box;

        offset = iCollisionPathZeroVector;
        box.vx = *(int16_t *)(frame + 0x108);
        box.vy = *(int16_t *)(frame + 0x10a);
        box.vz = *(int16_t *)(frame + 0x10c);
        box.vy -= 6;
        position.vy = box.vy + offset.vy;
    }
    iCollisionGobjBasicUpdate_Path((struct SfPuGobj *)gobj, (struct SfPuCollision *)frame,
                                   &position, &motion, 1);
}
/* SF3 unit: collision_gobj_basic_update_path | CollisionGobjBasicUpdate_Path */
#include "sf3/recovered.h"
#include "sf3/path_update.h"

/* CollisionGobjBasicUpdate_Path: SYPHON.MAP name (byte-matches SF2 CollisionGobjBasicUpdate_Path; formerly guessed as
   GobjCollisionCheckAtPosition). The non-human path update: zero motion vector (iCollisionPathZeroVector, guessed name),
   position copied from the gobj frame, then iCollisionGobjBasicUpdate_Path(gobj, frame, &position, &motion, 0).
   Compiled with gcc-2.7.2-psx. */

void CollisionGobjBasicUpdate_Path(uint8_t *gobj)
{

    SfPathVector *frame;
    SfPathVector position;
    SfPathVector motion;
    motion = iCollisionPathZeroVector;
    frame = *(SfPathVector **)(gobj + 0x0c);
    position = *frame;
    iCollisionGobjBasicUpdate_Path((struct SfPuGobj *)gobj, (struct SfPuCollision *)frame,
                                   &position, &motion, 0);
}

/* SF3 unit: i_collision_gobj_basic_update_floor | iCollisionGobjBasicUpdate_Floor */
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

/* SF3 unit: collision_basic_update_floor | CollisionGobjBasicUpdate_Floor */
#include "sf3/recovered.h"

void CollisionGobjBasicUpdate_LOS(SfAddress gobj);
void iCollisionGobjBasicUpdate_Floor(SfAddress gobj);

void CollisionGobjBasicUpdate_Floor(SfAddress gobj)
{
    if (*(uint8_t *)(uintptr_t)(gobj + 0x26u) == 9) {
        CollisionGobjBasicUpdate_LOS(gobj);
    } else {
        iCollisionGobjBasicUpdate_Floor(gobj);
    }
}

/* SF3 unit: collision_gobj_update | CollisionGobjUpdate */
#include "sf3/recovered.h"

/* CollisionGobjUpdate: name and callee names from the SF2 prototype SYPHON.MAP (neighbour after CollisionGobjBasicUpdate_Floor, same 404-byte size and call sequence as SF2 0x8008EF68); per-frame collision update for grab/detector-motion modes. */

/* Name and callee names from the SF2 prototype SYPHON.MAP (same 404-byte size and call sequence as SF2 0x8008EF68). */
typedef struct SfCollisionMode {
    uint8_t mode_00;
    uint8_t opaque_01[3];
    uint32_t flags_04;
    int32_t push_08[3];
    uint8_t opaque_14[0x108];
    uint8_t enable_11c[3];
} SfCollisionMode;

extern void iCollisionGobjUpdateModeGrab(uint8_t *gobj);
extern void iCollisionGobjUpdateModeDetectorMotion(uint8_t *gobj);
extern void iCollisionGobjHandleLowCeiling(uint8_t *gobj);
extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
extern void EGSFrameUpdateHierarchy(uint8_t *frame);
extern void iCollisionGobjUpdateFallState(uint8_t *gobj);
extern void iCollisionGobjUpdateInAir(uint8_t *gobj);
extern void iCollisionGobjUpdateRotation(uint8_t *gobj);

#define COLLISION(g) (*(uint8_t **)((g) + 0x0c))
#define COLLISION_FLAGS(g) (*(uint32_t *)(COLLISION(g) + 0x154))
#define COLLISION_MODE(g) (*(SfCollisionMode **)(COLLISION(g) + 0x160))

void CollisionGobjUpdate(uint8_t *gobj)
{
    SfCollisionMode *mode;

    COLLISION_FLAGS(gobj) &= ~0x100000;
    COLLISION_FLAGS(gobj) &= ~0x40000;
    COLLISION_FLAGS(gobj) &= ~0x1000000;
    COLLISION_FLAGS(gobj) &= ~2;
    COLLISION_FLAGS(gobj) &= ~1;
    switch (COLLISION_MODE(gobj)->mode_00) {
    case 1:
        iCollisionGobjUpdateModeGrab(gobj);
        break;
    case 3:
        iCollisionGobjUpdateModeDetectorMotion(gobj);
        break;
    default:
        return;
    }
    mode = COLLISION_MODE(gobj);
    mode->push_08[0] = 0;
    mode->push_08[1] = 0;
    mode->push_08[2] = 0;
    mode->enable_11c[0] = 1;
    mode->enable_11c[1] = 1;
    mode->enable_11c[2] = 1;
    mode->flags_04 |= 4;
    iCollisionGobjHandleLowCeiling(gobj);
    if ((*(uint8_t **)(gobj + 8))[10] & 2 || COLLISION_MODE(gobj)->mode_00 == 1)
        MovementGobjUpdatePosition(gobj, 1, 0);
    EGSFrameUpdateHierarchy(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c));
    iCollisionGobjUpdateFallState(gobj);
    iCollisionGobjUpdateInAir(gobj);
    iCollisionGobjUpdateRotation(gobj);
}
/* SF3 unit: collision_gobj_basic_update_los | CollisionGobjBasicUpdate_LOS */
#include "sf3/recovered.h"

/* CollisionGobjBasicUpdate_LOS (SF2 SYPHON.MAP name): per-frame collision update for gobjs that use a
 * line-of-sight ray instead of the face lists - integrates velocity, casts _LOSPoint2Point from the position to the predicted
 * end point, handles the train roof / special floor cases and the flat (wall) case, damages a hit gobj, applies push/velocity
 * correction with friction and restitution, sets the floor flags and the shadow projection, then updates position.
 * Based on Claude's SF3 match-main round 27 lo10 draft. SfCbl names are inferred.
 * FORCED: stack layout, temporary lifetimes and register bindings are listed in shared_functions.json. */

typedef struct SfCblVec {
    int32_t x, y, z, pad;
} SfCblVec;

typedef struct SfCblObj {
    SfCblVec pos;
    uint8_t pad10[64];
    SfCblVec vel;
    SfCblVec base;
    SfCblVec push;
    uint8_t pad80[130];
    uint8_t b102;
    uint8_t pad103[3];
    int16_t floorY;
    uint8_t pad108[16];
    int16_t restitution;
    int16_t friction;
    uint8_t pad11c[56];
    uint32_t flags;
    uint8_t *shadow;
} SfCblObj;

typedef struct SfCblGobj {
    uint8_t pad00[2];
    int16_t id;
    uint8_t pad04[8];
    SfCblObj *obj;
    uint8_t pad10[21];
    uint8_t slot;
    uint8_t type;
} SfCblGobj;

typedef struct SfCblOther {
    uint8_t pad00[32];
    SfCblVec vel;
} SfCblOther;

typedef struct SfCblRay {
    SfCblVec *from;
    SfCblVec *to;
    uint8_t *gobj;
    int32_t w0c;
    uint8_t pad10[12];
    uint8_t *hit;
    SfCblVec *hitPos;
    SfCblVec *hitNormal;
    int32_t w28;
    int32_t w2c;
    int32_t w30;
} SfCblRay;

typedef struct SfCblHitRec {
    uint8_t pad00[8];
    int32_t type;
    uint8_t pad0c[60];
    uint8_t *face;
} SfCblHitRec;

typedef struct SfCblShadow {
    uint8_t pad00[64];
    uint32_t flags;
    uint8_t pad44[52];
    SfCblVec pos;
    SfCblVec normal;
} SfCblShadow;

extern void EGSMath_VectorModulus(SfCblVec *v, int32_t *out);

static inline int32_t SfCblMod(SfCblVec *v, int32_t *out)
{
    EGSMath_VectorModulus(v, out);
    return *out;
}

static inline int32_t SfCblMin(int32_t b, int32_t a)
{
    if (b < a)
        a = b;
    return a;
}

void CollisionGobjBasicUpdate_LOS(uint8_t *gobj)
{
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *D_8012D7B4;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info;
    extern int16_t npcGrenadeThrowerID[];
    extern int16_t gSysInfo;
    extern SfCblHitRec *losHitsSorted[];
    extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b);
    extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
    extern void _LOSPoint2Point(SfCblRay *ray);
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t target, int32_t amount, int32_t kind);
    extern uint8_t ShadowCalculateProjectionMatrix(SfCblVec *normal, uint8_t *out);
    extern void iCollisionGobjUpdateFallState(uint8_t *gobj);
    extern void iCollisionGobjBasicUpdateInAir(uint8_t *gobj, int32_t in_air);
    extern void iCollisionGobjUpdateRotation(uint8_t *gobj);
#define G ((SfCblGobj *)gobj)
#define O (G->obj)
    SfCblVec pos;
    SfCblVec hitPos;
    SfCblVec hitNormal;
    SfCblVec vel;
    SfCblVec dir;
    SfCblVec next;
    SfCblVec end;
    SfCblVec push;
    SfCblVec rel;
    SfCblVec tang;
    SfCblVec nrm;
    /* FORCED: stack_shaping_union - retail keeps the LOS ray, the flat-case vector and its length, the normal and other-velocity
     * copies, modulus outputs and final floor pos/normal pair in one frame slot at sp+208. */
    union {
        SfCblRay ray;
        struct {
            SfCblVec v;
            int32_t len;
        } seg;
        SfCblVec v[2];
        int32_t len;
    } tmp;
    /* FORCED: stack_shaping_struct - the hit byte and dot/proj/along/ratio live in memory right after the scratch slot
     * (sp+264..280) in retail. */
    struct {
        uint8_t hit;
        int32_t dot;
        int32_t proj;
        int32_t along;
        int32_t ratio;
    } res;
    uint8_t big;
    uint8_t human;
    uint8_t special;
    uint8_t moving;
    SfCblShadow *shadow;
    int32_t id;
    int32_t len;
    int32_t gap;
    uint8_t flat;
    uint8_t onTrain;
    uint8_t *other;
    int32_t floorY;

    big = G->type == 9;
    human = G->type == 1 || G->type == 2;
    if (human) {
        shadow = (SfCblShadow *)O->shadow;
    } else {
        shadow = 0;
    }
    special = 0;
    if (big) {
        special = O->b102 == 2;
    }
    O->flags &= ~0x100000;
    O->flags &= ~0x40000;
    O->flags &= ~0x1000000;
    O->flags &= ~2;
    O->flags &= ~1;
    if (big) {
        O->flags &= ~0x400;
    }
    pos = O->pos;
    if (big) {
        if (gMultiPlayerFlag) {
            if (gobj != D_8012D7B4) {
                id = *(int16_t *)(gPlayer2Info + 2);
            } else {
                id = *(int16_t *)(gPlayerInfo + 2);
            }
        } else if (gobj == D_8012D7B4) {
            id = *(int16_t *)(gPlayerInfo + 2);
        } else {
            id = npcGrenadeThrowerID[G->slot];
        }
    } else {
        id = G->id;
    }
    MovementGobjUpdateVelocity(gobj, 1, 0);
    other = 0;
    len = 32;
    if (human) {
        len = 192;
    }
    gap = 16;
    flat = 0;
    vel = O->vel;
    next.x = pos.x + vel.x / 4096;
    next.y = pos.y + vel.y / 4096;
    next.z = pos.z + vel.z / 4096;
    GTEMath_VectorNormal((uint32_t *)&vel, (uint32_t *)&dir);
    end.x = next.x + dir.x * len / 4096;
    end.y = next.y + dir.y * len / 4096;
    end.z = next.z + dir.z * len / 4096;
    if (pos.x != end.x || pos.y != end.y || pos.z != end.z) {
        if (!special) {
            tmp.ray.from = &pos;
            tmp.ray.to = &end;
            tmp.ray.gobj = gobj;
            tmp.ray.w0c = 0;
            tmp.ray.hit = &res.hit;
            tmp.ray.hitPos = &hitPos;
            tmp.ray.hitNormal = &hitNormal;
            tmp.ray.w28 = 0;
            tmp.ray.w2c = 0;
            tmp.ray.w30 = 0;
            _LOSPoint2Point(&tmp.ray);
        }
        moving = 0; /* FORCED: retain both moving initializations. */
        if (special) {
            int32_t floor = O->floorY;

            if (floor + gap >= next.y && next.y < pos.y) {
                hitPos.y = floor;
                res.hit = 0;
                hitNormal.x = 0;
                hitNormal.y = 4096;
                hitNormal.z = 0;
                hitPos.x = next.x;
                hitPos.z = next.z;
            } else {
                res.hit = 1;
            }
        } else {
            if (!res.hit) {
                int32_t s;

                flat = 0; /* FORCED: repeat the reset on the contact path. */
                if (human) {
                    flat = __builtin_abs(hitNormal.y) < 2896;
                }
                tmp.seg.v.x = hitPos.x - next.x;
                tmp.seg.v.y = hitPos.y - next.y;
                tmp.seg.v.z = hitPos.z - next.z;
                s = EGSMathFIXMul(tmp.seg.v.x, hitNormal.x) + EGSMathFIXMul(tmp.seg.v.y, hitNormal.y) + EGSMathFIXMul(tmp.seg.v.z, hitNormal.z);
                res.dot = s;
                if (flat) {
                    gap = 96;
                    tmp.seg.v.y = 0;
                    /* FORCED: reuse the dot sum for its sign. */
                    if (s <= 0) {
                        s = s >> 31;
                    } else {
                        s = 1;
                    }
                    EGSMath_VectorModulus(&tmp.seg.v, &tmp.seg.len);
                    res.dot = s * tmp.seg.len;
                }
                res.dot = -res.dot - gap;
                if (res.dot > 0) {
                    res.hit = 1;
                }
            }
            if (pos.y >= -31807 && next.y >= -31807 && end.y >= -31807) {
                int32_t gidx;
                int32_t index;
                SfCblHitRec *hits;
                SfCblGobj *g;

                if (res.hit) {
                    goto done;
                }
                hits = losHitsSorted[0];
                if (hits != 0) {
                    if (hits->type == 1 || hits->type == 2) {
                        index = *(uint16_t *)(hits->face + 20) & 0x3ff;
                    } else {
                        index = -1;
                    }
                } else {
                    index = -1;
                }
                /* FORCED: copy the block-local index into gidx at the join. */
                gidx = index;
                if (gidx >= 0) {
                    g = (SfCblGobj *)gGobjArray[gidx];
                } else {
                    g = 0;
                }
                res.hit = 1;
                if (hits->type == 2 && g != 0 && g->type != 15) {
                    DamageGOBJ(id, id, gidx, 100, 2194);
                } else if (g == 0 || (g->type != 1 && g->type != 2)) {
                    res.hit = 0;
                    other = (uint8_t *)g;
                }
            } else {
                hitPos.y = -31807;
                res.hit = 0;
                hitNormal.x = 0;
                hitNormal.y = 4096;
                hitNormal.z = 0;
                hitPos.x = next.x;
                hitPos.z = next.z;
            }
        }
        if (!res.hit) {
            moving = 0;
            if (flat) {
                push.x = -vel.x;
                push.y = -vel.y;
                push.z = -vel.z;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
            } else {
                push.x = hitPos.x - next.x;
                push.y = hitPos.y - next.y;
                push.z = hitPos.z - next.z;
                push.x *= 4096;
                push.y *= 4096;
                push.z *= 4096;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
                tmp.v[0] = hitNormal;
                push.x = tmp.v[0].x * gap;
                push.y = tmp.v[0].y * gap;
                push.z = tmp.v[0].z * gap;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
            }
            {
                /* FORCED: the push load reuses the object register after both address calculations. */
                register SfCblObj *o asm("$2") = O;
                register int32_t bx asm("$3") = o->base.x;
                register int32_t px asm("$2") = o->push.x;
                register int32_t rx asm("$4") = bx + px;

                rel.x = rx;
            }
            rel.y = O->base.y + O->push.y;
            rel.z = O->base.z + O->push.z;
            if (other != 0) {
                SfCblOther *oo = *(SfCblOther **)(other + 12);

                if (oo != 0) {
                    tmp.v[0] = oo->vel;
                    rel.x -= tmp.v[0].x;
                    rel.y -= tmp.v[0].y;
                    rel.z -= tmp.v[0].z;
                    if (gameObjectsInfo[((SfCblGobj *)other)->id * 76 + 42] == 113) {
                        moving = 1;
                    }
                }
            }
            res.proj = EGSMathFIXMul(rel.x, hitNormal.x) + EGSMathFIXMul(rel.y, hitNormal.y) + EGSMathFIXMul(rel.z, hitNormal.z);
            nrm.x = EGSMathFIXMul(hitNormal.x, res.proj);
            nrm.y = EGSMathFIXMul(hitNormal.y, res.proj);
            nrm.z = EGSMathFIXMul(hitNormal.z, res.proj);
            tang.x = rel.x - nrm.x;
            tang.y = rel.y - nrm.y;
            tang.z = rel.z - nrm.z;
            res.along = EGSMathFIXMul(rel.x, hitNormal.x) + EGSMathFIXMul(rel.y, hitNormal.y) + EGSMathFIXMul(rel.z, hitNormal.z);
            if (res.along <= 0) {
                int32_t fr = O->friction;
                int32_t a;
                int32_t b;

                a = SfCblMod(&nrm, &tmp.len);
                b = SfCblMod(&rel, &tmp.len);
                if (b != 0) {
                    res.ratio = EGSMathFIXDiv(a, b);
                } else {
                    res.ratio = 0;
                }
                res.ratio = SfCblMin(res.ratio, 4096);
                if (big && gSysInfo == 1) {
                    res.ratio = 3686;
                }
                {
                    int32_t k = -(fr * res.ratio / 4096);

                    tang.x = EGSMathFIXMul(tang.x, k);
                    tang.y = EGSMathFIXMul(tang.y, k);
                    tang.z = EGSMathFIXMul(tang.z, k);
                }
                O->push.x += tang.x;
                O->push.y += tang.y;
                O->push.z += tang.z;
                {
                    int32_t k = -O->restitution - 4096;

                    nrm.x = EGSMathFIXMul(nrm.x, k);
                    nrm.y = EGSMathFIXMul(nrm.y, k);
                    nrm.z = EGSMathFIXMul(nrm.z, k);
                }
                O->push.x += nrm.x;
                O->push.y += nrm.y;
                O->push.z += nrm.z;
            }
            if (big && ((uint32_t)(nrm.x + 0xccc0) > 0x19980 || (uint32_t)(nrm.y + 0xccc0) > 0x19980 || (uint32_t)(nrm.z + 0xccc0) > 0x19980)) {
                O->flags |= 0x400;
            }
            O->flags |= 0x100000;
            if (hitNormal.y >= 2048) {
                O->flags |= 2;
                if (hitNormal.y >= 2896) {
                    O->flags |= 0x40000;
                } else {
                    O->flags |= 0x1000000;
                }
            } else {
                O->flags |= 1;
            }
            if (!big && (O->flags & 0x40000) && !moving) {
                SysPostMessage(24, 4, G->id, G->id, 666, 0, 0, 0);
            }
        }
    }
done:
    {
        floorY = -32767;
        if (O->flags & 2) {
            floorY = hitPos.y;
            tmp.v[0] = hitPos;
            tmp.v[1] = hitNormal;
            if (human) {
                shadow->flags = (shadow->flags & ~2) | ((ShadowCalculateProjectionMatrix(&hitNormal, (uint8_t *)shadow + 372) & 1) << 1);
            }
        } else {
            tmp.v[0].x = 0;
            tmp.v[0].y = 0;
            tmp.v[0].z = 0;
            tmp.v[1].x = 0;
            tmp.v[1].y = 0;
            tmp.v[1].z = 0;
            if (human) {
                shadow->flags &= ~2;
            }
        }
        if (!special) {
            O->floorY = floorY;
        }
        if (shadow != 0) {
            SfCblShadow *s = (SfCblShadow *)O->shadow;

            s->pos = tmp.v[0];
            s->normal = tmp.v[1];
        }
    }
    MovementGobjUpdatePosition(gobj, 1, 0);
    if (human) {
        iCollisionGobjUpdateFallState(gobj);
        iCollisionGobjBasicUpdateInAir(gobj, -((O->flags & 2) == 0) & 0x3fffffff);
    }
    iCollisionGobjUpdateRotation(gobj);
#undef O
#undef G
}

/* SF3 unit: collision_gobj_register_shake | CollisionGobjRegisterShake */
#include "sf3/recovered.h"

/* CollisionGobjRegisterShake: name and callee names from the SF2 prototype SYPHON.MAP (same 600-byte size and call sequence as SF2 0x8009005C); turns a collision force above a threshold into a camera shake scaled by sqrt(mass), for the player camera(s). */

/* Name and callee names from the SF2 prototype SYPHON.MAP (same 600-byte size and call sequence as SF2 0x8009005C). */
typedef struct SfShakeVector {
    int32_t vx, vy, vz, pad;
} SfShakeVector;

extern uint8_t *gPlayerGobj1[] __asm__("gPlayerInfo");
extern uint8_t *gPlayerGobj2[] __asm__("gPlayerInfo+0x594");
extern uint8_t *gPlayerCamera1[] __asm__("gPlayerInfo+0xF8");
extern uint8_t *gPlayerCamera2[] __asm__("gPlayerInfo+0x68C");
extern uint8_t gMultiPlayerFlag_far[];
extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
extern int32_t SquareRoot12(int32_t value);
extern void GameCameraShakeStart(uint8_t *camera, int32_t a, int32_t b, int32_t c, SfShakeVector *shake,
                                 uint8_t *source, int32_t d);

void CollisionGobjRegisterShake(uint8_t *gobj, int32_t *force, int32_t threshold)
{
    int32_t modulus[2];
    SfShakeVector shake;
    int32_t scale;

    EGSMath_VectorModulus(force, modulus);
    if (threshold < modulus[0]) {
        scale = *(int32_t *)(*(uint8_t **)(gobj + 0x0c) + 0x120);
        if (scale < 0)
            scale = 4096;
        scale = SquareRoot12(scale * 10);
        shake.vx = scale * (abs(force[0]) / 4096) / 4096;
        shake.vy = scale * (abs(force[1]) / 4096) / 4096;
        shake.vz = scale * (abs(force[2]) / 4096) / 4096;
        if (gobj == gPlayerGobj1[0] || gobj == gPlayerGobj2[0]) {
            shake.vx = EGSMathFIXMul(shake.vx, 409);
            shake.vy = EGSMathFIXMul(shake.vy, 409);
            shake.vz = EGSMathFIXMul(shake.vz, 409);
            GameCameraShakeStart(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF8), 0, 2, 2, &shake, 0, 0);
        } else {
            shake.vx = EGSMathFIXMul(shake.vx, 82);
            shake.vy = EGSMathFIXMul(shake.vy, 82);
            shake.vz = EGSMathFIXMul(shake.vz, 82);
            GameCameraShakeStart(gPlayerCamera1[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
            if (gMultiPlayerFlag_far[0])
                GameCameraShakeStart(gPlayerCamera2[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
        }
    }
}
/* SF3 unit: i_collision_get_normal_and_tangent_forces | iCollisionGetNormalAndTangentForces */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800975C4: iCollisionGetNormalAndTangentForces (3,288 bytes), ported from SF2 main c7c3889 with SF2's two register
 * bindings and its empty asm keep-live removed (not needed in SF3) and the contact normal read through the Contact view.
 * SfLosVector restated locally (SF2 header type). Linked .text is 3,296: 8 trailing alignment bytes are unowned.
 */
typedef struct SfLosVector { int32_t vx, vy, vz, pad; } SfLosVector;

/* Pick up to three independent contact normals, moving the selected faces to
 * the front. Split the normal component among them and return the tangent via out. */
int iCollisionGetNormalAndTangentForces(int32_t *force, int32_t *out, SfLosVector *direction, int32_t *mag,
                                        uint8_t **faces, int32_t *count)
{
    typedef struct {
        int x, y, z, pad;
    } Vec;
    typedef struct {
        Vec normal, tangent, axis, test, basis[3];
        int dot, check;
    } Work;
    typedef struct {
        uint8_t pad[68];
        Vec normal;
        uint8_t unused[20];
        Vec reaction;
        int weight;
    } Contact;
    extern Vec forceBasis[];
    extern int forceWeights[];
    extern void OuterProduct12(Vec *, Vec *, SfLosVector *);
    extern int EGSMath_VectorModulus(int *, int *);
    extern int32_t EGSMathINT_SolveLinear2VectorEquationForParameters(int32_t *, uint32_t *);
    Work w;
    int scalars[2];
    int n = 0, best, j, minimum;
#define F (*(Vec *)force)
#define D (*(Vec *)direction)
#define NORMAL(i) (((Contact *)faces[i])->normal)
#define REACTION(i) (((Contact *)faces[i])->reaction)
#define WEIGHT(i) (((Contact *)faces[i])->weight)
#define DOT(a, b) (EGSMathFIXMul((a).x, (b).x) + EGSMathFIXMul((a).y, (b).y) + EGSMathFIXMul((a).z, (b).z))
#define MUL(v, a, k)                                                                                       \
    (v).x = EGSMathFIXMul((a).x, k);                                                                       \
    (v).y = EGSMathFIXMul((a).y, k);                                                                       \
    (v).z = EGSMathFIXMul((a).z, k)
#define DIV(v, a, k)                                                                                       \
    (v).x = EGSMathFIXDiv((a).x, k);                                                                       \
    (v).y = EGSMathFIXDiv((a).y, k);                                                                       \
    (v).z = EGSMathFIXDiv((a).z, k)
#define SUB(v, a, b)                                                                                       \
    (v).x = (a).x - (b).x;                                                                                 \
    (v).y = (a).y - (b).y;                                                                                 \
    (v).z = (a).z - (b).z
#define ZERO(v)                                                                                            \
    (v).x = 0;                                                                                             \
    (v).y = 0;                                                                                             \
    (v).z = 0
/* Retail spills the first coefficient before the contact store, the rest after it. */
#define ASSIGN(i)                                                                                          \
    {                                                                                                      \
        int weight = EGSMathFIXDiv(forceWeights[2 * i + 1], forceWeights[2 * i]);                          \
        int factor = scalars[0];                                                    \
        int y;                                                                                             \
        if (i == 0) {                                                                                      \
            scalars[1] = weight;                                                                           \
            WEIGHT(i) = weight;                                                                            \
        } else {                                                                                           \
            WEIGHT(i) = weight;                                                                            \
            scalars[1] = weight;                                                                           \
        }                                                                                                  \
        forceBasis[i].x = EGSMathFIXMul(forceBasis[i].x, factor);                                          \
        forceBasis[i].y = EGSMathFIXMul(forceBasis[i].y, scalars[0]);                                      \
        forceBasis[i].z = EGSMathFIXMul(forceBasis[i].z, scalars[0]);                                      \
        REACTION(i).x = EGSMathFIXMul(forceBasis[i].x, scalars[1]);                                        \
        y = EGSMathFIXMul(forceBasis[i].y, scalars[1]);                                                    \
        factor = scalars[1];                                                                               \
        REACTION(i).y = y;                                                                                 \
        REACTION(i).z = EGSMathFIXMul(forceBasis[i].z, factor);                                            \
    }
    do {
        switch (n) {
        case 0:
            w.axis = F;
            break;
        case 1:
            w.axis = w.tangent;
            break;
        case 2:
            w.axis = w.tangent;
            break;
        }
        best = -1;
        minimum = 0x7fffffff;
        for (j = n; j < *count; j++) {
            w.test = NORMAL(j);
            w.dot = DOT(w.axis, w.test);
            if (((!n && w.dot < 0) || w.dot < -13088) && w.dot < minimum) {
                switch (n) {
                case 0:
                    best = j;
                    minimum = w.dot;
                    break;
                case 1:
                    w.check = DOT(w.basis[0], w.test);
                    if (abs(w.check) < 3851) {
                        best = j;
                        minimum = w.dot;
                    }
                    break;
                case 2:
                    w.check = DOT(w.basis[0], w.test);
                    if (abs(w.check) < 3851) {
                        w.check = DOT(w.basis[1], w.test);
                        if (abs(w.check) < 3851) {
                            best = j;
                            minimum = w.dot;
                        }
                    }
                    break;
                }
            }
        }
        if (best >= 0) {
            uint8_t *tmp;
            w.basis[n] = NORMAL(best);
            switch (n) {
            case 0:
                MUL(w.normal, w.basis[0], minimum);
                SUB(w.tangent, F, w.normal);
                break;
            case 1:
                OuterProduct12(&w.basis[1], &w.basis[0], direction);
                GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
                *mag = DOT(F, D);
                {
                    int x = EGSMathFIXMul(direction->vx, *mag);
                    int y = direction->vy;
                    w.tangent.x = x;
                    w.tangent.y = EGSMathFIXMul(y, *mag);
                    w.tangent.z = EGSMathFIXMul(direction->vz, *mag);
                }
                SUB(w.normal, F, w.tangent);
                break;
            case 2:
                w.normal = F;
                ZERO(w.tangent);
                break;
            }
            tmp = faces[best];
            faces[best] = faces[n];
            faces[n] = tmp;
            n++;
        }
    } while (n < 3 && best >= 0);
    switch (n) {
    case 1:
        EGSMath_VectorModulus(&w.tangent.x, mag);
        if (*mag) {
            DIV(D, w.tangent, *mag);
        } else {
            ZERO(D);
        }
        break;
    case 2:
        break;
    case 3:
        *mag = 0;
        ZERO(D);
        break;
    }
    *count = n;
    *(Vec *)out = w.tangent;
    switch (*count) {
    case 1:
        REACTION(0) = w.normal;
        WEIGHT(0) = 4096;
        break;
    case 2:
        forceBasis[0] = NORMAL(0);
        forceBasis[1] = NORMAL(1);
        EGSMath_VectorModulus(&w.normal.x, scalars);
        DIV(forceBasis[2], w.normal, scalars[0]);
        EGSMathINT_SolveLinear2VectorEquationForParameters(&forceBasis[0].x, (uint32_t *)forceWeights);
        ASSIGN(0);
        ASSIGN(1);
        break;
    case 3:
        forceBasis[0] = NORMAL(0);
        forceBasis[1] = NORMAL(1);
        forceBasis[2] = NORMAL(2);
        EGSMath_VectorModulus(&w.normal.x, scalars);
        DIV(forceBasis[3], w.normal, scalars[0]);
        EGSMathINT_SolveLinear3VectorEquationForParameters(&forceBasis[0].x, (uint32_t *)forceWeights);
        ASSIGN(0);
        ASSIGN(1);
        ASSIGN(2);
        break;
    }
#undef F
#undef D
#undef NORMAL
#undef REACTION
#undef WEIGHT
#undef DOT
#undef MUL
#undef DIV
#undef SUB
#undef ZERO
#undef ASSIGN
    return 1;
}

/* SF3 unit: collision_gobj_get_relative_velocity_and_relative_force | iCollisionGobjGetRelativeVelocityAndRelativeForce */
#include "sf3/recovered.h"

/* iCollisionGobjGetRelativeVelocityAndRelativeForce: SYPHON.MAP name by position (SF2 0x80090F8C, same size, nine
 * EGSMathFIXMul calls). Relative velocity of an object against another (or the world) and the relative force:
 * the object's acceleration scaled by its mass (+0x120, FIX 1.0 = 4096 skips the scaling) minus the difference
 * of the two mass-scaled velocities. Always returns 1. Field names are authored. */
typedef struct SfRelVec { int32_t x, y, z, pad; } SfRelVec;

int32_t iCollisionGobjGetRelativeVelocityAndRelativeForce(uint8_t *gobj, uint8_t *other, SfRelVec *velocity,
                                                          SfRelVec *force)
{
    SfRelVec vel;
    SfRelVec other_vel;
    SfRelVec acc;
    SfRelVec other_acc;
    SfRelVec momentum;
    SfRelVec other_momentum;
    SfRelVec delta;
    int32_t mass;

    vel = *(SfRelVec *)(*(uint8_t **)(gobj + 12) + 96);
    acc = *(SfRelVec *)(*(uint8_t **)(gobj + 12) + 112);
    mass = *(int32_t *)(*(uint8_t **)(gobj + 12) + 288);
    if (mass == 4096) {
        momentum = vel;
    } else {
        momentum.x = EGSMathFIXMul(vel.x, mass);
        momentum.y = EGSMathFIXMul(vel.y, mass);
        momentum.z = EGSMathFIXMul(vel.z, mass);
    }
    if (other != 0 && *(uint8_t **)(other + 12) != 0) {
        other_vel = *(SfRelVec *)(*(uint8_t **)(other + 12) + 96);
        other_acc = *(SfRelVec *)(*(uint8_t **)(other + 12) + 112);
        velocity->x = vel.x - other_vel.x;
        velocity->y = vel.y - other_vel.y;
        velocity->z = vel.z - other_vel.z;
        if (mass == 4096) {
            other_momentum = other_vel;
        } else {
            other_momentum.x = EGSMathFIXMul(other_vel.x, mass);
            other_momentum.y = EGSMathFIXMul(other_vel.y, mass);
            other_momentum.z = EGSMathFIXMul(other_vel.z, mass);
        }
    } else {
        other_acc.x = 0;
        other_acc.y = 0;
        other_acc.z = 0;
        *velocity = vel;
        other_momentum.x = 0;
        other_momentum.y = 0;
        other_momentum.z = 0;
    }
    delta.x = other_momentum.x - momentum.x;
    delta.y = other_momentum.y - momentum.y;
    delta.z = other_momentum.z - momentum.z;
    if (mass == 4096) {
        *force = acc;
    } else {
        force->x = EGSMathFIXMul(acc.x, mass);
        force->y = EGSMathFIXMul(acc.y, mass);
        force->z = EGSMathFIXMul(acc.z, mass);
    }
    force->x -= delta.x;
    force->y -= delta.y;
    force->z -= delta.z;
    return 1;
}
/* SF3 unit: collision_physics_gobj_get_push | iCollisionPhysicsGobjGetPush */
#include "sf3/recovered.h"

/* Claude's SF2 push-response port (MIT, see LICENSE), with SF3's camera
 * pointer at +248. FORCED: work layout, register hints, staged Y stores
 * and empty constraints are disclosed in the MAIN manifest. */
int32_t iCollisionPhysicsGobjGetPush(uint8_t *object, uint8_t *detector,
                                    int32_t *velocityOut, int32_t *forceOut)
{
    typedef struct { int32_t xyz[3]; unsigned :32; } PushVector;
    typedef struct PushAngles {
        int16_t x, y, z, pad;
    } PushAngles;
    typedef union PushDirection {
        uint16_t halfwords[4];
        PushAngles angles;
    } PushDirection;
    extern void pushMemClear(void *, int32_t, uint32_t) __asm__("memset");
    extern void pushRotation(const PushAngles *, int16_t *) __asm__("RotMatrixYXZ");
    struct {
        int32_t forward[4], lateral[4];
        int32_t scaled[4], surface[4];
        int8_t addX, addY, addZ;
        uint8_t pad[5];
        int32_t forceLateral, forceForward, velocityLateral, velocityForward;
        int32_t motion[4];
        int32_t strafeNormal[4];
        union {
            int16_t matrix[16];
            int32_t projected[8];
        } result;
        PushAngles angles;
        PushDirection input;
        int32_t forceDot, velocityDot;
    } work;
    uint8_t *gobj = object;
    uint8_t *transform, *collision;
    register uint8_t *surface __asm__("$2");
    int32_t scale;
    int32_t *velocity, *force;

#define WORD(base, off) (*(int32_t *)((base) + (off)))
#define HALF(base, off) (*(int16_t *)((base) + (off)))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define HOLD(value) __asm__("" : "=r"(value) : "0"(value))
#define ADD3(dst, src) do { \
    (dst)[0] += (src)[0]; \
    (dst)[1] += (src)[1]; \
    (dst)[2] += (src)[2]; \
} while (0)
#define SCALE3(dst, src, multiplier) do { \
    (dst)[0] = EGSMathFIXMul((src)[0], (multiplier)); \
    (dst)[1] = EGSMathFIXMul((src)[1], (multiplier)); \
    (dst)[2] = EGSMathFIXMul((src)[2], (multiplier)); \
} while (0)
/* Keep the previous product live while loading the next multiply's inputs. */
#define SCALE_CONTACT(first, normal, offset) do { \
    int32_t arg0, arg1; \
    int32_t product; \
    product = EGSMathFIXMul((first), WORD(collision, offset)); \
    arg0 = (normal)[1]; \
    arg1 = WORD(collision, offset); \
    work.scaled[0] = product; \
    work.scaled[1] = EGSMathFIXMul(arg0, arg1); \
    work.scaled[2] = EGSMathFIXMul((normal)[2], WORD(collision, offset)); \
} while (0)
#define DOT_LOCALS register int32_t y __asm__("$17"); int32_t x, z;
#define DOT(out, lhs, rhs) do { \
    int32_t first; \
    DOT_LOCALS \
    first = (lhs)[0]; \
    x = EGSMathFIXMul(first, (rhs)[0]); \
    y = EGSMathFIXMul((lhs)[1], (rhs)[1]); \
    z = EGSMathFIXMul((lhs)[2], (rhs)[2]); \
    (out) = x + y + z; \
} while (0)
#define PROJECT3(dst, normal, source, slot) do { \
    int32_t dot, factor; \
    int32_t lane, secondLane, secondFactor; \
    int32_t firstResult; \
    DOT(dot, source, normal); \
    lane = (normal)[0]; \
    factor = dot; \
    (slot) = factor; \
    firstResult = EGSMathFIXMul(lane, factor); \
    secondLane = (normal)[1]; \
    secondFactor = (slot); \
    (dst)[0] = firstResult; \
    (dst)[1] = EGSMathFIXMul(secondLane, secondFactor); \
    (dst)[2] = EGSMathFIXMul((normal)[2], slot); \
} while (0)
#define ADD_SURFACE(out, slotA, slotB) do { \
    int32_t addX, addY, addZ; \
    addX = work.addX; \
    if (addX) { \
        addZ = work.addZ; \
        if (addZ) { \
            (out)[0] += work.surface[0]; \
            (out)[2] += work.surface[2]; \
            goto added##slotA; \
        } \
        PROJECT3(work.scaled, work.lateral, work.surface, work.slotA); \
    } else { \
        PROJECT3(work.scaled, work.forward, work.surface, work.slotB); \
    } \
    ADD3(out, work.scaled); \
added##slotA: \
    addY = work.addY; \
    if (addY) \
        (out)[1] += work.surface[1]; \
} while (0)

    transform = PTR(gobj, 12);
    velocity = velocityOut;
    scale = WORD(transform, 288);
    collision = PTR(transform, 352);
    force = forceOut;
    velocity[0] = 0;
    velocity[1] = 0;
    velocity[2] = 0;
    force[0] = 0;
    force[1] = 0;
    force[2] = 0;
    if (detector == PTR(collision, 288)) {
        uint8_t *rotation = PTR(PTR(gobj, 8), 12);
        int32_t x, y, z;
        x = HALF(rotation, 4);
        work.forward[0] = x;
        y = HALF(rotation, 10);
        x = -x;
        work.forward[1] = y;
        z = HALF(rotation, 16);
        y = -y;
        work.forward[1] = y;
        work.lateral[1] = 0;
        work.lateral[2] = x;
        work.forward[2] = z;
        work.lateral[0] = z;

        if (WORD(collision, 4) & 4) {
            if (WORD(collision, 8)) {
                SCALE_CONTACT(z, work.lateral, 8);
                ADD3(force, work.scaled);
            }
            if (WORD(collision, 16)) {
                SCALE_CONTACT(work.forward[0], work.forward, 16);
                ADD3(force, work.scaled);
            }
            force[1] += WORD(collision, 12);
        } else {
            *(PushVector *)force = *(PushVector *)(collision + 8);
        }
        *(PushVector *)velocity = *(PushVector *)force;

        if (scale != 4096 && scale) {
            velocity[0] = EGSMathFIXDiv(velocity[0], scale);
            velocity[1] = EGSMathFIXDiv(velocity[1], scale);
            velocity[2] = EGSMathFIXDiv(velocity[2], scale);
        }
        {
            register int32_t addX __asm__("$2"), addY, addZ;
            work.addX = addX = !((int8_t *)collision)[284];
            {
                register int32_t raw __asm__("$3") = ((int8_t *)collision)[285];
                HOLD(raw);
                work.addY = addY = !raw;
            }
            addZ = !((int8_t *)collision)[286];
            work.addZ = addZ;
            if (addX)
                goto addSurface;
            addX = addY;
            if (addX)
                goto addSurface;
            addX = addZ;
            if (!addX)
                goto strafe;
addSurface:
            surface = PTR(collision, 288);
            *(PushVector *)work.surface = *(PushVector *)(surface + 144);
            ADD_SURFACE(force, forceLateral, forceForward);
            if (scale != 4096 && scale)
                SCALE3(force, force, scale);
            if (force[1] <= 0)
                force[1] = 0;

            surface = PTR(collision, 288);
            *(PushVector *)work.surface = *(PushVector *)(surface + 80);
            ADD_SURFACE(velocity, velocityLateral, velocityForward);
            if (velocity[1] <= 0)
                velocity[1] = 0;
        }
    }

strafe:
#undef DOT_LOCALS
#define DOT_LOCALS int32_t x, y, z;
    {
        PushDirection *input;
        uint8_t *rotation;
        register int32_t clear __asm__("$5");
        int32_t pureStrafe = (uint8_t)JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(gobj);
        input = &work.input;
        if (!pureStrafe)
            goto done;

        rotation = PTR(gobj, 32);
        rotation = PTR(rotation, 248);
        __asm__("" : : "r"(rotation) : "$5");
        clear = 0;
        HOLD(clear);
        do {
            int32_t v0 = WORD(rotation, 64);
            register int32_t v1 __asm__("$6") = WORD(rotation, 68);
            register int32_t v2 __asm__("$7") = WORD(rotation, 72);
            register int32_t v3 __asm__("$8") = WORD(rotation, 76);
            work.motion[0] = v0;
            work.motion[1] = v1;
            work.motion[2] = v2;
            work.motion[3] = v3;
        } while (0);
        {
            int32_t bytes = sizeof(work.input);
            HOLD(bytes);
            work.motion[2] = 0;
            work.motion[0] = 0;
            pushMemClear(input, clear, bytes);
        }
        work.input.halfwords[0] = work.motion[0];
        work.input.halfwords[1] = work.motion[1];
        work.input.halfwords[2] = work.motion[2];
        work.angles = work.input.angles;
        pushRotation(&work.angles, work.result.matrix);
        work.strafeNormal[0] = work.result.matrix[2];
        work.strafeNormal[1] = work.result.matrix[5];
        work.strafeNormal[2] = work.result.matrix[8];
        PROJECT3(work.result.projected, work.strafeNormal, force, work.forceDot);
        force[0] -= work.result.projected[0];
        force[1] -= work.result.projected[1];
        force[2] -= work.result.projected[2];
        PROJECT3(work.result.projected, work.strafeNormal, velocity, work.velocityDot);
        velocity[0] -= work.result.projected[0];
        velocity[1] -= work.result.projected[1];
        velocity[2] -= work.result.projected[2];
    }
done:
    return 1;
#undef ADD_SURFACE
#undef PROJECT3
#undef DOT
#undef SCALE_CONTACT
#undef SCALE3
#undef ADD3
#undef DOT_LOCALS
#undef HOLD
#undef PTR
#undef HALF
#undef WORD
}

/* SF3 unit: collision_physics_vector_project_on_faces | iCollisionPhysicsVectorProjectOnFaces */
#include "sf3/recovered.h"

/* iCollisionPhysicsVectorProjectOnFaces: SYPHON.MAP name. */

/* iCollisionPhysicsVectorProjectOnFaces (SYPHON.MAP, between CollisionGobjBasicUpdate_Floor's helpers; EGSMathFIXMul,
 * EGSMath_VectorModulus). count 1: removes the component of the vector along the first face's normal (+0x44);
 * count 2: keeps only the component along the given direction; count 3: zero. The optional modulus receives the
 * result's length. The dot products are stored through a pointer (addressable locals, retail keeps them on the
 * stack); the direction is a struct so its loads may pass the dot store, as in retail. */

typedef struct SfProjVector { int32_t vx, vy, vz, pad; } SfProjVector;

void iCollisionPhysicsVectorProjectOnFaces(int32_t *vector, uint8_t **faces, int32_t count, SfProjVector *direction,
                                           int32_t *result, int32_t *modulus)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
#define VECTOR_DOT(a, b, d) ({ int32_t *d_ = (d); *d_ = EGSMathFIXMul((a)[0], (b)[0]) + EGSMathFIXMul((a)[1], (b)[1]) + EGSMathFIXMul((a)[2], (b)[2]); })
    int32_t proj[3];
    int32_t dot;
    int32_t dot2;

    if (count == 1) {
        VECTOR_DOT(vector, (int32_t *)(*faces + 0x44), &dot);
        proj[0] = EGSMathFIXMul(*(int32_t *)(*faces + 0x44), dot);
        proj[1] = EGSMathFIXMul(*(int32_t *)(*faces + 0x48), dot);
        proj[2] = EGSMathFIXMul(*(int32_t *)(*faces + 0x4C), dot);
        result[0] = vector[0] - proj[0];
        result[1] = vector[1] - proj[1];
        result[2] = vector[2] - proj[2];
        if (modulus) {
            EGSMath_VectorModulus(result, modulus);
        }
    } else if (count == 2) {
        VECTOR_DOT(vector, &direction->vx, &dot2);
        result[0] = EGSMathFIXMul(direction->vx, dot2);
        result[1] = EGSMathFIXMul(direction->vy, dot2);
        result[2] = EGSMathFIXMul(direction->vz, dot2);
        if (modulus) {
            *modulus = dot2 < 0 ? -dot2 : dot2;
        }
    } else if (count == 3) {
        result[0] = 0;
        result[1] = 0;
        result[2] = 0;
        if (modulus) {
            *modulus = 0;
        }
    }
#undef VECTOR_DOT
}

/* SF3 unit: collision_face_friction_force | iCollisionPhysicsFaceGetFrictionForceValue */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_init.c, SF2 retail 0x800968DC); names from the SF2 SYPHON.MAP. */

int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t *face, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus((int32_t *)(face + 0x68), &modulus);
    *force = EGSMathFIXMul(*(int32_t *)(face + 0x84), modulus);
    return 1;
}

/* SF3 unit: collision_kinetic_friction_force | iCollisionPhysicsGetKineticFrictionForce */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_init.c, SF2 retail 0x80096930); names from the SF2 SYPHON.MAP. */

int32_t iCollisionPhysicsGetKineticFrictionForce(int32_t *velocity, int32_t friction, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus(velocity, &modulus);
    if (friction < modulus) {
        force[0] = EGSMathFIXMul(velocity[0], -friction);
        force[1] = EGSMathFIXMul(velocity[1], -friction);
        force[2] = EGSMathFIXMul(velocity[2], -friction);
        force[0] = EGSMathFIXDiv(force[0], modulus);
        force[1] = EGSMathFIXDiv(force[1], modulus);
        force[2] = EGSMathFIXDiv(force[2], modulus);
    } else {
        force[0] = -velocity[0];
        force[1] = -velocity[1];
        force[2] = -velocity[2];
    }
    return 1;
}

/* SF3 unit: collision_physics_apply_squish | iCollisionPhysicsApplySquish */
#include "sf3/recovered.h"

/* iCollisionPhysicsApplySquish (SYPHON.MAP name, SF2 byte-match counterpart; zero-vector initialiser in .rdata 0x8010D7A0) */

/* iCollisionPhysicsApplySquish (SYPHON.MAP; EGSMath_VectorModulus, EGSMathFIXMul). Sums the normals (+0x44) of the
 * faces whose normal y (+0x48) is at least the limit at info+0x1C; when any qualify, each such normal is scaled by
 * the squish strength (0x19998 for a type-2 gobj with type bits 1 and 19 set, else 0xCCCC; divided by the length of
 * the summed normal when more than one face qualifies) and subtracted from the velocity. Local names are authored; the strength reuses the loop counter (as retail's\n * register use shows) and only the first product is stored through an integer-cast address (gcc 2.7.2 alias rule). */

void iCollisionPhysicsApplySquish(uint8_t *gobj, uint8_t *info, uint8_t **faces, int32_t count, int32_t *velocity)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        uint32_t one_ = 1; \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = one_ << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t vx, vy, vz, pad; } SqVector;
    typedef struct { uint8_t pad_00[0x44]; int32_t normal[3]; } SqFace;
    typedef struct { SqFace *face; } SqFaceRef;
    SqVector sum = {0, 0, 0, 0};
    int32_t push[3];
    int32_t modulus;
    int32_t i;
    int32_t hits;
    int32_t scale;
    uint8_t *type;

    hits = 0;
    for (i = 0; i < count; i++) {
        if (*(int32_t *)(faces[i] + 0x48) >= *(int16_t *)(info + 0x1C)) {
            sum.vx += *(int32_t *)(faces[i] + 0x44);
            sum.vy += *(int32_t *)(faces[i] + 0x48);
            hits++;
            sum.vz += *(int32_t *)(faces[i] + 0x4C);
        }
    }
    if (hits > 0) {
        type = *(uint8_t **)(gobj + 0x10);
        if (type[0xC] == 2 && BIT_ARRAY_TEST(type, 1) && BIT_ARRAY_TEST(type, 19)) {
            i = 0x19998;
        } else {
            i = 0xCCCC;
        }
        scale = i;
        if (hits >= 2) {
            EGSMath_VectorModulus(&sum.vx, &modulus);
            scale = (i << 12) / modulus;
        }
        for (i = 0; i < count; i++) {
            if (*(int32_t *)((faces[i]) + 0x48) >= *(int16_t *)(info + 0x1C)) {
                int32_t *out = push;
                *(int32_t *)((uint32_t)push + 0) = EGSMathFIXMul(*(int32_t *)((faces[i]) + 0x44), -scale);
                out[1] = EGSMathFIXMul(((SqFaceRef *)&faces[i])->face->normal[1], -scale);
                out[2] = EGSMathFIXMul(*(int32_t *)((faces[i]) + 0x4C), -scale);
                velocity[0] += push[0];
                velocity[1] += push[1];
                velocity[2] += push[2];
            }
        }
    }
#undef BIT_ARRAY_TEST
}
/* SF3 unit: collision_physics_gobj_detector_motion | CollisionPhysicsGobj_DetectorMotion */
#include <stdint.h>

/* CollisionPhysicsGobj_DetectorMotion (SF3 0x80099420, 1652 bytes): detector contact response. Clears the sliding
 * bit of the physics flags (keeping the previous state and the can-slide bit), finds the highest contact face's
 * object, gets the relative velocity/force and the push, splits the force into normal and tangent parts over the
 * contact faces, projects the velocity onto them, picks static or kinetic friction per face (floor or wall
 * coefficients of the detector, combined with the face coefficient unless either is 1.0), sums the friction and
 * registers the reaction force (squish first unless disabled), then stores the new sliding bit.
 * Name from the SF2 twin (SF2 claude-main 0x80096CD8 CollisionPhysicsGobj_DetectorMotion, same size; its source
 * is register-asm throughout) and the SF1 counterpart; fresh natural C from the retail code with the SF2/SF1
 * logic as a guide.
 *
 * FORCED: 2 constructs (owner rules 2026-12-13, last resort; row "forced_match"):
 *   the contact-face array parameter is copied into a local ('faces = contacts;' after the physics lookup).
 *   Without the copy gcc keeps the parameter copy at function entry and sched2 fills the first load-delay slots
 *   with the a2/a3 moves (1640 B, first block only; local/r14 dm2.c). Other forms tried (~30 compiles): flags
 *   store through a pointer, flags &= ~1, statement orders, K&R definition, a memory barrier (1648 B).
 *   2-word normalMagnitude array (added by the publisher): iCollisionGetNormalAndTangentForces writes only *mag; the second
 *   word only places the slot at 152..159 like retail. A scalar does not match.
 *   Natural keys: the coefficient selection is a per-branch macro (retail repeats the 4096 tests in all four
 *   branches and cross-jumps the tails); the normal-force output is a 2-word array (retail frame slot 152..159).
 */
typedef struct { int32_t x, y, z, pad; } DmVec;

typedef struct {
    uint8_t pad00[72];
    int32_t normalY;
    uint8_t pad4C[12];
    DmVec motion;
    uint8_t pad68[20];
    int32_t staticCoef;
    int32_t kineticCoef;
    int32_t coef;
    uint8_t *object;
} DmFace;

typedef struct {
    uint8_t pad00[28];
    int16_t floorMinY;
    int16_t floorMaxY;
    int32_t wallStatic;
    int32_t wallKinetic;
    int32_t floorStatic;
    int32_t floorKinetic;
} DmDetector;

typedef struct {
    uint8_t pad00[4];
    uint32_t flags;
    uint8_t pad08[4];
    int32_t noSquish;
    uint8_t pad10[280];
    int32_t hold;
} DmPhysics;

typedef struct {
    uint8_t pad00[352];
    DmPhysics *physics;
} DmMove;

typedef struct {
    uint8_t pad00[12];
    DmMove *move;
} DmGobj;

extern void iCollisionGobjGetRelativeVelocityAndRelativeForce(DmGobj *gobj, uint8_t *other, DmVec *velocity, DmVec *force);
extern int32_t iCollisionPhysicsGobjGetPush(uint8_t *gobj, uint8_t *detector, int32_t *velocity, int32_t *force);
extern void iCollisionGetNormalAndTangentForces(DmVec *force, DmVec *tangent, DmVec *direction, int32_t *normal, DmFace **faces, int32_t *count);
extern void iCollisionPhysicsVectorProjectOnFaces(DmVec *in, DmFace **faces, int32_t count, DmVec *direction, DmVec *out, int32_t *length);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern void iCollisionPhysicsFaceGetFrictionForceValue(DmFace *face, int32_t *value);
extern void iCollisionPhysicsGetKineticFrictionForce(DmVec *motion, int32_t value, DmVec *out);
extern void iCollisionPhysicsApplySquish(DmGobj *gobj, DmDetector *detector, DmFace **faces, int32_t count, DmVec *force);
extern void PhysicsGobjRegisterForce(DmGobj *gobj, DmVec *force);

#define DM_COEF(face, a, b) \
    if ((a) == 4096) \
        (face)->coef = (b); \
    else if ((b) == 4096) \
        (face)->coef = (a); \
    else \
        (face)->coef = EGSMathFIXMul((a), (b))

int32_t CollisionPhysicsGobj_DetectorMotion(DmGobj *gobj, int32_t unused, DmDetector *detector, DmFace **contacts, int32_t count)
{
    DmVec velocity;
    DmVec force;
    DmVec pushVelocity;
    DmVec pushForce;
    DmVec normalForce;
    DmVec tangentForce;
    DmVec direction;
    DmVec reaction;
    int32_t normalMagnitude[2]; /* FORCED: frame-shaping array; the callee writes one word (publisher r7: a scalar does not match) */
    DmVec projected;
    DmVec sumFriction;
    DmVec faceFriction;
    int32_t speed;
    int32_t friction;
    DmPhysics *physics;
    uint32_t flags;
    uint8_t wasSliding;
    uint8_t canSlide;
    uint8_t sliding;
    int32_t staticFriction;
    int32_t i;
    DmFace **faces; /* FORCED: copy of 'contacts' */

    physics = gobj->move->physics;
    faces = contacts; /* FORCED: parameter copy (see header) */
    flags = physics->flags;
    wasSliding = flags & 1;
    canSlide = (flags >> 1) & 1;
    physics->flags = flags & ~1;
    if (count == 0)
        return 1;
    {
        int32_t top = 0x80000001;
        uint8_t *topObject = 0;
        for (i = 0; i < count; i++) {
            if (top < faces[i]->normalY) {
                topObject = faces[i]->object;
                top = faces[i]->normalY;
            }
        }
        iCollisionGobjGetRelativeVelocityAndRelativeForce(gobj, topObject, &velocity, &force);
    }
    iCollisionPhysicsGobjGetPush((uint8_t *)gobj, (uint8_t *)detector, &pushVelocity.x, &pushForce.x);
    if (physics->hold == 0) {
        velocity.x += pushVelocity.x;
        velocity.y += pushVelocity.y;
        velocity.z += pushVelocity.z;
        force.x += pushForce.x;
        force.y += pushForce.y;
        force.z += pushForce.z;
    } else {
        velocity.y += pushVelocity.y;
        force.y += pushForce.y;
    }
    iCollisionGetNormalAndTangentForces(&force, &tangentForce, &direction, normalMagnitude, faces, &count);
    normalForce.x = force.x - tangentForce.x;
    normalForce.y = force.y - tangentForce.y;
    normalForce.z = force.z - tangentForce.z;
    if (count == 0)
        return 1;
    if (physics->hold != 0 && count != 3) {
        pushVelocity.y = 0;
        pushForce.y = 0;
        iCollisionPhysicsVectorProjectOnFaces(&pushVelocity, faces, count, &direction, &pushVelocity, 0);
        iCollisionPhysicsVectorProjectOnFaces(&pushForce, faces, count, &direction, &pushForce, 0);
        velocity.x += pushVelocity.x;
        velocity.y += pushVelocity.y;
        velocity.z += pushVelocity.z;
        force.x += pushForce.x;
        force.y += pushForce.y;
        force.z += pushForce.z;
    }
    reaction.x = 0;
    reaction.y = 0;
    reaction.z = 0;
    iCollisionPhysicsVectorProjectOnFaces(&velocity, faces, count, &direction, &projected, &speed);
    for (i = 0; i < count; i++)
        faces[i]->motion = projected;
    if (wasSliding == 0 ? speed >= 14401 : speed >= 7841)
        sliding = canSlide;
    else
        sliding = 0;
    sumFriction.x = 0;
    sumFriction.y = 0;
    sumFriction.z = 0;
    staticFriction = 0;
    for (i = 0; i < count; i++) {
        if (faces[i]->normalY >= detector->floorMinY && faces[i]->normalY <= detector->floorMaxY) {
            if (sliding == 0) {
                DM_COEF(faces[i], faces[i]->staticCoef, detector->floorStatic);
            } else {
                DM_COEF(faces[i], faces[i]->kineticCoef, detector->floorKinetic);
            }
        } else if (sliding == 0) {
            DM_COEF(faces[i], faces[i]->staticCoef, detector->wallStatic);
        } else {
            DM_COEF(faces[i], faces[i]->kineticCoef, detector->wallKinetic);
        }
        iCollisionPhysicsFaceGetFrictionForceValue(faces[i], &friction);
        if (sliding != 0) {
            iCollisionPhysicsGetKineticFrictionForce(&faces[i]->motion, friction, &faceFriction);
            sumFriction.x += faceFriction.x;
            sumFriction.y += faceFriction.y;
            sumFriction.z += faceFriction.z;
        } else {
            staticFriction += friction;
        }
    }
    if (sliding != 0) {
        reaction.x = -normalForce.x;
        reaction.y = -normalForce.y;
        reaction.z = -normalForce.z;
        reaction.x += sumFriction.x;
        reaction.y += sumFriction.y;
        reaction.z += sumFriction.z;
    } else if (normalMagnitude[0] < staticFriction || canSlide == 0) {
        reaction.x = -force.x;
        reaction.y = -force.y;
        reaction.z = -force.z;
    } else {
        sliding = 1;
        reaction.x = -normalForce.x;
        reaction.y = -normalForce.y;
        reaction.z = -normalForce.z;
    }
    if (physics->noSquish == 0)
        iCollisionPhysicsApplySquish(gobj, detector, faces, count, &reaction);
    PhysicsGobjRegisterForce(gobj, &reaction);
    physics->flags = (physics->flags & ~1) | sliding;
    return 1;
}
