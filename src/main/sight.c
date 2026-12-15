/* SF3 unit: los_get_gobj_los_test_point | LOSGetGobjLOSTestPoint */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_losget_gobj_lostest_point.c, adapted to SF3 (SF3 reorders the checks and tests the frame list pointer); names from the SF2 SYPHON.MAP. */

void LOSGetGobjLOSTestPoint(uint8_t *gobj, int *point)
{
    int *frame;
    if ((unsigned char)(gobj[38] - 1) < 2 && (*(int *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 16) + 40) & 0x400000)
        && *(int *)(gobj + 12) && !((*(uint8_t **)(gobj + 8))[8] & 0x10)
        && (frame = *(int **)(*(uint8_t **)(gobj + 8) + 24)) != 0) {
        frame = *(int **)frame;
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1] - 8;
    } else {
        frame = *(int **)(*(uint8_t **)(gobj + 8) + 12);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1];
    }
}
/* SF3 unit: los_point2point | _LOSPoint2Point */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80058608 (992 bytes). _LOSPoint2Point: SF2 prototype SYPHON.MAP name (0x80054B90, unique best opcode-
 * shape twin, ratio 0.942). Own SF3 reconstruction following the SF1 decomp's _LOSPoint2Point (zm2283145 SF1 project,
 * src/recovered/counterpart_matches.c, SF1 0x8003A3C8), including its duplicated hit-info clears in both arms (gcc
 * cross-jumps them; the merged tail keeps retail's argument scheduling). SF3 differences: plain /2 halving; the
 * context sector is the request's to_obj when from_obj is the 666 sentinel and to_obj != -1, else the player camera
 * gobj's sector (+0x1A0); the collision walk is GTELOSLoop(ctx, 1, from_obj == 666); the optional window pass only
 * reports losResultCount != 0 and copies dummyCobjInfo tagged with the first result gobj (no WindowLOSLoop call). */
int32_t _LOSPoint2Point(void *request)
{
    typedef struct SfLosVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosVec;
    typedef struct SfLosHitInfo {
        uint32_t obj;
        uint8_t kind;
        uint8_t b05;
        uint8_t b06;
        uint8_t b07;
        uint8_t b08;
        uint8_t pad09[3];
        uint32_t w0c;
        uint32_t w10;
    } SfLosHitInfo;
    typedef struct SfLosRequest {
        SfLosVec *from;
        SfLosVec *to;
        uint32_t from_obj;
        uint32_t to_obj;
        uint8_t opaque10[12];
        uint8_t *no_hit;
        SfLosVec *hit_pos;
        SfLosVec *hit_normal;
        SfLosHitInfo *hit_info;
        uint8_t *window_hit;
        SfLosHitInfo *window_info;
    } SfLosRequest;
    typedef struct SfLosContext {
        int16_t sector;
        uint8_t pad02[2];
        uint32_t w04;
        uint8_t want_none;
        uint8_t opaque09[151];
        uint32_t ignore;
        uint32_t target;
        uint8_t first;
        uint8_t pad_a9[3];
        SfLosVec from;
        SfLosVec delta;
        SfLosVec mid;
        int32_t radius;
        int32_t length;
        int32_t half_length;
        int32_t nearest;
        uint8_t hit;
        uint8_t pad_ed[3];
        SfLosVec hit_pos;
        SfLosVec hit_normal;
        SfLosHitInfo hit_info;
    } SfLosContext;
    extern int32_t sfLosResultCount[] __asm__("losResultCount");
    extern int32_t losResultGobjs[];
    extern SfLosHitInfo dummyCobjInfo;
    extern uint8_t **sfLosPlayerCamera[] __asm__("gPlayerCameraF8");
    extern void GTELOSLoop(void *ctx, int32_t a1, int32_t a2);
    extern void EGSMath_VectorModulus_l(SfLosVec *v, int32_t *out) __asm__("EGSMath_VectorModulus");
    SfLosRequest *r = (SfLosRequest *)request;
    SfLosVec from;
    SfLosVec delta;
    SfLosVec half;
    SfLosVec mid;
    SfLosContext ctx;
    int32_t length;
    int32_t half_length;

    from = *r->from;
    delta.x = r->to->x - r->from->x;
    delta.y = r->to->y - r->from->y;
    delta.z = r->to->z - r->from->z;
    EGSMath_VectorModulus_l(&delta, &length);
    half.x = delta.x / 2;
    half.y = delta.y / 2;
    half.z = delta.z / 2;
    mid.x = from.x + half.x;
    mid.y = from.y + half.y;
    mid.z = from.z + half.z;
    half_length = length / 2;
    if (r->from_obj == 666 && r->to_obj != -1) {
        ctx.sector = r->to_obj;
    } else {
        ctx.sector = *(int16_t *)(sfLosPlayerCamera[0][0] + 0x1A0);
    }
    ctx.w04 = 0;
    ctx.want_none = r->hit_pos == 0;
    ctx.from = from;
    ctx.delta = delta;
    ctx.mid = mid;
    ctx.ignore = r->from_obj;
    ctx.target = r->to_obj;
    ctx.radius = half_length + 0xF00;
    ctx.length = length;
    ctx.half_length = half_length;
    ctx.first = 1;
    ctx.nearest = 0x7FFFFFFF;
    ctx.hit = 0;
    ctx.hit_pos = *r->to;
    if (r->to_obj != 0) {
        ctx.hit_info.obj = r->to_obj;
        ctx.hit_info.kind = 2;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    } else {
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    }
    GTELOSLoop(&ctx, 1, r->from_obj == 666);
    if (r->no_hit != 0) {
        *r->no_hit = ctx.hit != 1;
    }
    if (r->hit_pos != 0) {
        *r->hit_pos = ctx.hit_pos;
        if (r->hit_normal != 0 && ctx.hit == 1) {
            *r->hit_normal = ctx.hit_normal;
        }
        if (r->hit_info != 0) {
            *r->hit_info = ctx.hit_info;
        }
    }
    if (r->window_hit != 0 && r->window_info != 0) {
        *r->window_hit = sfLosResultCount[0] != 0;
        {
            SfLosHitInfo *dummy = &dummyCobjInfo;
            dummy->kind = 2;
            dummy->obj = (uint32_t)losResultGobjs[0];
            *r->window_info = *dummy;
        }
    }
    return 0;
}

/* SF3 unit: los_point_along_direction | _LOSPointAlongDirection */
/* _LOSPointAlongDirection: name from the SF2 prototype SYPHON.MAP (0x80054F40); body follows the SF1 match (stores through an alias pointer to delta). */
#include <stdint.h>

typedef struct {
    int32_t *from;
    int32_t *to;
    void *source;
    void *target;
    int32_t *direction;
    void *opaque_14;
    int32_t distance;
} LOSInfo; /* layout from the SF1 match */

extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern int32_t _LOSPoint2Point(LOSInfo *los);

int32_t _LOSPointAlongDirection(LOSInfo *los)
{
    int32_t end[3];
    int32_t delta[3];
    int32_t *p = delta;

    p[0] = EGSMathFIXMul(los->direction[0], los->distance);
    p[1] = EGSMathFIXMul(los->direction[1], los->distance);
    p[2] = EGSMathFIXMul(los->direction[2], los->distance);
    end[0] = los->from[0] + delta[0];
    end[1] = los->from[1] + delta[1];
    end[2] = los->from[2] + delta[2];
    los->to = end;
    return (uint8_t)_LOSPoint2Point(los);
}


/* SF3 unit: los_point_along_angle_direction_yxz | _LOSPointAlongAngleDirectionYXZ */
#include "sf3/recovered.h"

/* _LOSPointAlongAngleDirectionYXZ: SYPHON.MAP name. Line-of-sight test along a direction given as YXZ angles: the unit
 * Z vector (sf_los_unit_z_8010D138, AUTHORED name) is rotated by the angles (+20), scaled by the distance (+24) and
 * added to the start point; the end point goes to +4, the target id (+12) is cleared to -1 and _LOSPoint2Point runs. */
int32_t _LOSPointAlongAngleDirectionYXZ(void *los_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfLosVec;
    typedef struct {
        int32_t *from;
        int32_t *to;
        void *source;
        int32_t target;
        int32_t *direction;
        void *angles;
        int32_t distance;
    } LOSInfo;
    extern const SfLosVec sf_los_unit_z_8010D138;
    extern int32_t EGSGeometry_VectorRotateYXZ(void *v, void *angles, void *out);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t _LOSPoint2Point(LOSInfo *los);
#define los ((LOSInfo *)los_arg)
    int32_t end[4];
    SfLosVec dir = sf_los_unit_z_8010D138;
    int32_t *p = &dir.vx;

    EGSGeometry_VectorRotateYXZ(&dir, los->angles, &dir);
    p[0] = EGSMathFIXMul(dir.vx, los->distance);
    p[1] = EGSMathFIXMul(dir.vy, los->distance);
    p[2] = EGSMathFIXMul(dir.vz, los->distance);
    end[0] = los->from[0] + dir.vx;
    end[1] = los->from[1] + dir.vy;
    end[2] = los->from[2] + dir.vz;
    los->to = end;
    los->target = -1;
    return (uint8_t)_LOSPoint2Point(los);
#undef los
}
/* SF3 unit: los_get_override_value | LOSGetOverrideValue */
/* LOSGetOverrideValue: name is a GUESS (SF3 routine reading the value LOSOverride stores in mLosOverride[3]). */
extern int mLosOverride[];

int LOSGetOverrideValue(void)
{
    return mLosOverride[3];
}


/* SF3 unit: los_copy_sorted_hits | LOSCopySortedHits */
#include "sf3/recovered.h"

/* LOSCopySortedHits: GUESSED name (SF3-only routine between iCobjRemove and CobjAddBulletCollisionBoxGobj, no SYPHON.MAP counterpart); globals losSortedCount/losHitsSorted as in los_process_hits.c. */

/* GUESSED name: SF3-only routine (between iCobjRemove and CobjAddBulletCollisionBoxGobj, no SYPHON.MAP counterpart).
 * Copies up to six sorted LOS hits (losHitsSorted / losSortedCount, see los_process_hits.c), skipping hits closer
 * than 2 units to the previous one, into a 40-byte-record list at +0x110 of the given result block. */
typedef struct SfLosVec4 { int32_t x, y, z, w; } SfLosVec4;
typedef struct SfLosSortedHit {
    int32_t id_00;
    int32_t distance_04;
    uint8_t pad_08[8];
    SfLosVec4 normal_10;
    SfLosVec4 point_20;
    uint8_t pad_30[0x18];
    int32_t data_48;
} SfLosSortedHit;
typedef struct SfLosHitRecord {
    int16_t id_00;
    int16_t distance_02;
    SfLosVec4 normal_04;
    SfLosVec4 point_14;
    int32_t data_24;
} SfLosHitRecord;
typedef struct SfLosHitList {
    uint8_t pad_00[0x10C];
    int32_t count_10c;
    SfLosHitRecord hits_110[6];
} SfLosHitList;

void LOSCopySortedHits(SfLosHitList *list)
{
    extern uint32_t losSortedCount;
    extern SfLosSortedHit *losHitsSorted[];
    int32_t last = 0;
    int32_t i;
    int32_t n = 0;

    for (i = 0; i < losSortedCount; i++) {
        SfLosSortedHit *hit;
        SfLosHitRecord *rec;

        if (i >= 6) {
            break;
        }
        hit = losHitsSorted[i];
        rec = &list->hits_110[n];
        if (last + 2 < hit->distance_04) {
            int32_t id = hit->id_00;

            last = hit->distance_04;
            rec->distance_02 = last;
            rec->id_00 = id;
            rec->normal_04 = hit->normal_10;
            rec->point_14 = hit->point_20;
            rec->data_24 = hit->data_48;
            n++;
        }
    }
    list->count_10c = i;
}
/* SF3 unit: hmd_los_loop | HMDLOSLoop */
#include "sf3/recovered.h"

/* HMDLOSLoop: name from the SF2 prototype SYPHON.MAP (same position and size, 516 bytes). Tests the LOS line against every HMD box of a game object (InitBxv2/LOSSetupGTE/LOSRotBoxV); for the top box of the player/NPC it uses the weapon hit box from gWeaponInfo. Returns a bit mask of hit boxes and stores the hit point/normal in losBlocker. losAnimFace/losLine/losBlocker names as in the other LOS files; SfLosBox layout is a guess. */

typedef struct SfLosVec4 { int32_t x, y, z, w; } SfLosVec4;
typedef struct SfLosBox {
    uint8_t pad_00[0x48];
    uint8_t out_48[0x10];
    SfLosVec4 normal_58;
    SfLosVec4 point_68;
    uint8_t pad_78[0x18];
    uint8_t *sub_90;
    uint8_t pad_94[4];
    uint8_t sub_98[0x0C];
    SfAddress frame_a4;
    uint8_t pad_a8[0x10];
} SfLosBox;
typedef struct SfLosHitRec {
    uint8_t pad_00[0x10];
    SfLosVec4 normal_10;
    SfLosVec4 point_20;
} SfLosHitRec;
typedef struct SfWeaponInfoRec {
    uint8_t *box;
    uint8_t pad_04[0x20];
} SfWeaponInfoRec;

extern int16_t losMaxDistance __asm__("losEndPointZ");
extern SfLosHitRec *losBlocker;
extern int32_t losAnimFaceMode[] __asm__("losAnimFace+0x14");
extern uint8_t losLine[];
extern SfAddress gPlayerInfoGobj[] __asm__("gPlayerInfo");
extern SfAddress gPlayer2InfoGobj[] __asm__("gPlayer2Info");
extern SfWeaponInfoRec gWeaponInfoBoxes[] __asm__("gWeaponInfo+4");
extern void InitBxv2(SfLosBox *box, uint8_t *faces, int32_t damage, uint32_t flags);
extern void LOSSetupGTE(SfAddress frame);
extern int32_t LOSRotBoxV(SfLosBox *box, int32_t dist, void *out, void *result);

uint32_t HMDLOSLoop(uint8_t *gobj)
{
    SfLosBox box;
    int32_t last;
    int32_t i;
    uint32_t mask;

    last = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 32) + 4);
    box.sub_90 = box.sub_98;
    losAnimFaceMode[0] = 3;
    mask = 0;
    for (i = last; i >= 0; i--) {
        SfAddress frame = ((SfAddress *)*(uint8_t **)(gobj + 24))[i];
        uint8_t *hmd = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 32);
        uint8_t *faces = hmd + *(int32_t *)(hmd + 20) + i * 32;
        if (i == last) {
            SfAddress g = gGobjArray[*(uint16_t *)(gobj + 20) & 0x3FF];
            int32_t idx;
            if (g == gPlayerInfoGobj[0] || g == gPlayer2InfoGobj[0]) {
                idx = *(int32_t *)(*(uint8_t **)(g + 32) + 228);
            } else {
                idx = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(g + 2) * 76 + 36) & 0x3F;
            }
            faces = gWeaponInfoBoxes[idx].box;
            if (faces == 0) {
                mask <<= 1;
                continue;
            }
            frame = ((SfAddress *)*(uint8_t **)(gobj + 24))[8];
        }
        box.frame_a4 = frame;
        InitBxv2(&box, faces, 0, 0);
        LOSSetupGTE(frame);
        mask <<= 1;
        if (LOSRotBoxV(&box, losMaxDistance, box.out_48, losLine)) {
            losBlocker->point_20 = box.point_68;
            mask |= 1;
            losBlocker->normal_10 = box.normal_58;
        }
    }
    return mask;
}

/* SF3 unit: los_get_sort_order | LOSGetSortOrder */
/* SF3 MAIN 0x8009AE2C: ported from SF2 src/recovered/sf2_sweep_round11.c (LOSGetSortOrder) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* LOSGetSortOrder: Finds the nearest line-of-sight hits ahead of and behind the end point and picks the sort order for the gap between them. */
int LOSGetSortOrder(void)
{
    extern int16_t losEndPointZ;
    extern uint32_t losSortedCount;
    extern uint8_t *losHitsSorted[];
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    int32_t behind = -1;
    int32_t ahead = -1;
    int16_t near = 0;
    int16_t far = 0;
    uint32_t i;
    int32_t ref = losEndPointZ - 16;

    for (i = 0; i < losSortedCount; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t z = *(int32_t *)(hit + 4);

        if (ref < z) {
            if (*(int32_t *)(hit + 20) < 500) {
                ahead = z;
                break;
            }
        } else if (z < ref) {
            uint8_t ok = 1;

            if (*(int32_t *)(hit + 8) == 1) {
                uint8_t *o = *(uint8_t **)(gGobjArray_l[0][*(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3FF] + 8);
                int32_t r = (o[10] & 0x20) || (*(int32_t *)(*(uint8_t **)(o + 16) + 40) & 0x8000);
                ok = r;
            }
            if (ok)
                behind = *(int32_t *)(hit + 4);
        }
    }
    if (behind >= 0 && ref - behind < 500)
        near = behind;
    if (ahead >= 0 && ahead - ref < 500)
        far = ahead;
    if (far != 0 && near != 0) {
        int32_t gap = far - near;
        int32_t level;
        int32_t d1, d0, step, r;
        uint8_t closer;

        if (gap < 90)
            return 0;
        level = gap < 150 ? 3 : gap < 500 ? 2 : gap < 800;
        d1 = far - ref;
        d0 = ref - near;
        closer = d0 < d1;
        step = 20 >> level;
        if ((d1 - d0 >= 0 ? d1 - d0 : d0 - d1) < 10)
            return 0;
        if (level == 3 && !closer)
            return -3;
        r = step;
        if (!closer)
            r = -r;
        return r;
    }
    if (near != 0 && ref - near < 125)
        return 20;
    return -20;
}

/* SF3 unit: init_bxv2 | InitBxv2 */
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

/* SF3 unit: init_bxv | InitBxv */
#include "sf3/recovered.h"

void InitBxv2(SfAddress faces, SfAddress gobj, int32_t damage, uint32_t flags);

void InitBxv(SfAddress gobj)
{
    InitBxv2(gobj + 48, gobj, (*(uint32_t *)(uintptr_t)(gobj + 0x28u) & 0x8000) ? 666 : 0, 0);
}

/* SF3 unit: transform_gobj_face_to_world | TransformGobjFaceToWorld */
#include "sf3/recovered.h"

/* TransformGobjFaceToWorld: SYPHON.MAP name (SF2 counterpart at the same position before GTELOSFinish, same 204-byte size, single call to ApplyMatrixSV). */

typedef struct SfTgMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTgMatrix;
typedef struct SfTgFace {
    uint8_t pad_00[0x14];
    int32_t count_14;
    int16_t *vertex_18[4];
} SfTgFace;

void TransformGobjFaceToWorld(SfTgFace *src, SfTgMatrix *matrix, SfTgFace *dst)
{
    extern int16_t *ApplyMatrixSV(SfTgMatrix *m, int16_t *in, int16_t *out);
    int32_t i;

    for (i = 0; i < src->count_14; i++) {
        ApplyMatrixSV(matrix, src->vertex_18[i], dst->vertex_18[i]);
        dst->vertex_18[i][0] += matrix->t[0];
        dst->vertex_18[i][1] += matrix->t[1];
        dst->vertex_18[i][2] += matrix->t[2];
    }
}

/* SF3 unit: los_setup_anim_face | iLOSSetupAnimFace */
#include "sf3/recovered.h"

/* iLOSSetupAnimFace: name is a GUESS (SF3 routine between TransformGobjFaceToWorld and GTELOSFinish; no SF2 counterpart of this size). Fills a 3- or 4-vertex animated face (count from the sign of the poly header word) with pointers into the vertex array using the poly's vertex indices. */

typedef struct SfLosPolySrc {
    uint8_t *poly_00;
    uint32_t *verts_04;
} SfLosPolySrc;
typedef struct SfLosAnimFaceOut {
    uint8_t pad_00[0x14];
    int32_t count_14;
    uint32_t *vertex_18[4];
} SfLosAnimFaceOut;

void iLOSSetupAnimFace(SfLosPolySrc *src, SfLosAnimFaceOut *face)
{
    uint8_t *poly = src->poly_00;
    int32_t count = 3;

    if (*(int32_t *)poly < 0)
        count = 4;
    face->count_14 = count;
    if (count == 3) {
        face->vertex_18[0] = &src->verts_04[poly[7]];
        face->vertex_18[1] = &src->verts_04[poly[10]];
        face->vertex_18[2] = &src->verts_04[poly[11]];
    } else if (count == 4) {
        face->vertex_18[0] = &src->verts_04[poly[7]];
        face->vertex_18[1] = &src->verts_04[poly[10]];
        face->vertex_18[2] = &src->verts_04[poly[8]];
        face->vertex_18[3] = &src->verts_04[poly[11]];
    }
}

/* SF3 unit: gte_los_finish | GTELOSFinish */
#include "sf3/recovered.h"

/* GTELOSFinish: name is a GUESS by position and role (SF2's GTELOSFinish at the same place is 672 bytes; SF3 split the face setup into iLOSSetupAnimFace). Intersects the LOS line with every candidate window face, records hits in losHitArray (max 20) and finishes with LOSVerifyHits. Global names losWindowCount/losHitCount/losHitArray follow the SF2 MAP; losWindowList, losAnimFace, losGobjFace, losLine are guesses. */

typedef struct SfLosWindow {
    uint8_t *poly_00;
    uint32_t *verts_04;
    uint8_t *gobj_08;
    int32_t data_0c;
} SfLosWindow;
typedef struct SfLosFaceBuf {
    uint8_t pad_00[0x14];
    int32_t count_14;
    uint32_t *vertex_18[4];
    uint8_t pad_28[0x28 - 0x28];
} SfLosFaceBuf;
typedef struct SfLosHitRec {
    uint8_t pad_00[8];
    int32_t data_08;
    int32_t type_0c;
    int32_t normal_10[4];
    int32_t point_20[4];
    uint8_t pad_30[0x18];
    uint8_t *gobj_48;
    uint8_t *poly_4c;
} SfLosHitRec;

void GTELOSFinish(uint8_t *los)
{
    extern uint32_t losWindowCount;
    extern uint32_t losHitCount;
    extern SfLosWindow losWindowList[];
    extern SfLosHitRec losHitArray[];
    extern SfLosFaceBuf losAnimFace;
    extern SfLosFaceBuf losGobjFace __asm__("tempAnimFace");
    extern uint8_t losLine[];
    extern void iLOSSetupAnimFace(SfLosWindow *window, SfLosFaceBuf *face);
    extern void TransformGobjFaceToWorld(SfLosFaceBuf *src, void *matrix, SfLosFaceBuf *dst);
    extern int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(uint8_t *line, SfLosFaceBuf *face, int32_t *point, int32_t *normal);
    extern void LOSVerifyHits(uint8_t *los);
    SfLosWindow *window;
    SfLosFaceBuf *face;
    SfLosHitRec *hit;
    uint8_t *poly;
    uint32_t i;
    int32_t count;

    for (i = 0; i < losWindowCount; i++) {
        face = &losAnimFace;
        window = &losWindowList[i];
        hit = &losHitArray[losHitCount];
        if (window->gobj_08)
            face = &losGobjFace;
        poly = window->poly_00;
        count = 3;
        if (*(int32_t *)poly < 0)
            count = 4;
        iLOSSetupAnimFace(window, &losAnimFace);
        if (window->gobj_08) {
            face->count_14 = count;
            TransformGobjFaceToWorld(&losAnimFace, *(void **)(window->gobj_08 + 0xC), face);
        }
        if (!LOSGeometry_GetIntersectLine2AnimFacePlane(losLine, face, hit->point_20, hit->normal_10)) {
            hit->gobj_48 = window->gobj_08;
            hit->poly_4c = poly;
            hit->data_08 = window->data_0c;
            hit->type_0c = 0;
            if (losHitCount < 19)
                losHitCount++;
        }
    }
    LOSVerifyHits(los);
}

/* SF3 unit: gte_los_loop | GTELOSLoop */
#include "sf3/scratchpad.h"

/* GTELOSLoop (SF3 0x8009B7A4, 1608 bytes): terrain line-of-sight pass. Clears the per-window hit slots, normalises
 * the ray, records the LOS source object and its weapon (player records: info word +228; others: object-info
 * weapon bits), nudges the origin back along the ray (projection 500 / 100), points the LOS frame along the ray,
 * records the end point and far clip, then visits the query sector and its linked sectors, testing each active
 * terrain model's bounds against both ray ends or its rotated box and drawing the hit sector's LOS polygons,
 * before the object LOS passes and GTELOSFinish on the scratchpad stack.
 * Name and structure from the SF2 twin GTELOSLoop (SF2 0x80099018, SYPHON.MAP name; SF2 claude-main
 * src/recovered/sf2_sweep_round37.c); SF3 additions written as C (three zeroed words at 0x800210A4, the source
 * object/weapon block, contactScratch, the model flag-8 skip; SF2's level-5 nearest-Z skip is gone, its 'skip'
 * flag remains).
 *
 * FORCED: 3 constructs (owner rules 2026-12-13, last resort; row "forced_match"):
 *   1 scratch_call_asm: GTELOSFinish is called inside SF_GL_FINISH (scratchpad stack switch + 3 argument moves +
 *     jal + restore, retail 0x8009BD88-0x8009BDB4): C cannot load the arguments before the stack switch.
 *   2 SF_LOAD_DELAY_NOP(): the load-delay nop after the restore (retail 0x8009BDB4, also the branch target of the
 *     losEndPointZ == 0 path).
 *   3 unused 24-byte local array 'unused' (retail frame is 136 bytes; spill slots 56..88). Without it the frame
 *     is 112 bytes and every stack offset differs (best natural: 1596 B, local/r14 gl1.c).
 */#include <stdint.h>

#ifdef SF_PS1_MATCHING
#define SF_GL_FINISH(q, w, f)                                                \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\t"        \
                      "jal GTELOSFinish\n\t" SF_SCRATCHPAD_STACK_LEAVE_ASM   \
                      : : "r" (q), "r" (w), "r" (f)                          \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define SF_GL_FINISH(q, w, f) GTELOSFinish((q), (w), (f))
#endif

typedef struct GlVec { int32_t x, y, z, pad; } GlVec;
typedef struct GlRay { int32_t w[8]; } GlRay;
typedef struct GlQuery {
    int16_t sector;
    uint8_t pad002[158];
    uint8_t *ignore;
    int32_t flag;
    uint8_t pad0a8[4];
    GlVec origin;
    GlVec dir;
    uint8_t pad0cc[20];
    int32_t endZ;
} GlQuery;
typedef struct GlBounds {
    int32_t min_x, pad04, min_z, pad0c, max_x, pad14, max_z, pad1c;
    int32_t sector;
    uint8_t pad24[12];
    uint8_t box[1];
} GlBounds;
typedef struct GlModel {
    int32_t active;
    uint8_t pad04[4];
    uint8_t flags;
    uint8_t pad09[7];
    GlBounds *bounds;
} GlModel;
typedef struct GlTerrSector { GlModel *model; uint8_t pad04[60]; } GlTerrSector;
typedef struct GlHit { uint8_t pad00[72]; GlModel *owner; uint8_t pad4c[4]; } GlHit;
typedef struct GlSectorHit { int32_t a, b, pad[2]; } GlSectorHit;
typedef struct GlLevData { uint8_t pad00[144]; uint8_t links[1][16]; } GlLevData;
typedef struct GlSectorInfo {
    int32_t info;
    uint8_t b4, b5, b6, b7, b8;
    uint8_t pad9[3];
    int32_t wc, w10;
} GlSectorInfo;
typedef struct GlObjectInfo { uint8_t pad00[36]; uint16_t weapon; uint8_t pad26[38]; } GlObjectInfo;

extern int32_t losSectorScratch[3];
extern int32_t losWindowCount;
extern int32_t D_80121EF8;
extern GlSectorHit D_80139A18[];
extern uint8_t *losSourceGobj;
extern int32_t losSourceWeapon;
extern uint8_t *gPlayerInfo;
extern uint8_t *sf_gPlayer2Info;
extern GlObjectInfo *gameObjectsInfo;
extern uint8_t contactFrame[];
extern int16_t losEndPointZ;
extern int32_t D_80139C60[3];
extern void *contactScratch;
extern uint8_t sf_ws_matrix_80123600[];
extern int32_t targetDistanceLimit;
extern int16_t D_801226B8;
extern int32_t losHitCount;
extern int16_t D_801226A4;
extern int32_t losLine[8];
extern void *losBlocker;
extern uint8_t *gLevData;
extern int32_t gTerrSectorCount;
extern uint8_t *gTerrSector;
extern GlSectorInfo D_80139BAC;
extern int32_t contactMode;
extern GlHit losHitArray[];

extern int32_t LOSVectorNormal(GlVec *v, GlVec *out);
extern void GsSetProjection(int32_t h);
extern void EGSFrameSetPosition(void *frame, void *rel, GlVec *pos);
extern void EGSFrameSetOrientation(void *frame, void *rel, GlVec *dir, int32_t roll);
extern void EGSDisplaySetAlternateViewpoint(void *frame);
extern int32_t LOSRotBoxV(void *box, int32_t dist, GlHit *out, GlVec *ray);
extern void EGSDisplayLOSSectorPolys(int32_t sector, uint8_t steep, uint8_t arg2, int16_t dist);
extern void GTELOSFinish(void *query, uint8_t windows, uint8_t flags);
extern void GobjLOSLoop(void *query, int32_t kind, int32_t flag);

#define Q ((GlQuery *)query)

void GTELOSLoop(void *query, uint8_t windows, uint8_t arg2)
{
    GlVec normal;
    int32_t unused[6]; /* FORCED: frame padding (see header) */
    uint8_t *ignore;
    int32_t flag;
    int32_t endZ;
    int32_t far;
    GlVec *origin;
    uint8_t *link;
    int32_t i;
    int32_t sector;
    int32_t skip;
    GlModel *model;
    GlBounds *b;
    GlHit *hit;
    int32_t ox, oz, ex, ez;
    uint8_t steep = 0;

    origin = &Q->origin;
    ignore = Q->ignore;
    flag = Q->flag;
    endZ = Q->endZ;
    losSectorScratch[2] = 0;
    losSectorScratch[0] = 0;
    losSectorScratch[1] = 0;
    losWindowCount = 0;
    D_80121EF8 = 0;
    for (i = 0; i < 20; i++) {
        D_80139A18[i].a = 0;
        D_80139A18[i].b = 0;
    }
    LOSVectorNormal(&origin[1], &normal);
    losSourceGobj = ignore;
    if (ignore != 0) {
        if (ignore == gPlayerInfo || ignore == sf_gPlayer2Info)
            losSourceWeapon = *(int32_t *)(*(uint8_t **)(ignore + 32) + 228);
        else
            losSourceWeapon = gameObjectsInfo[*(int16_t *)(ignore + 2)].weapon & 63;
    }
    if (ignore != 0 && ignore != (uint8_t *)666 && windows == 0) {
        origin->x -= (normal.x >> 6) + (normal.x >> 8);
        origin->y -= (normal.y >> 6) + (normal.y >> 8);
        D_80121EF8 = 80;
        origin->z -= (normal.z >> 6) + (normal.z >> 8);
        GsSetProjection(500);
    }
    if (ignore != 0 && flag == -1) {
        origin->x -= (normal.x >> 6) + (normal.x >> 7);
        origin->y -= (normal.y >> 6) + (normal.y >> 7);
        D_80121EF8 = 96;
        origin->z -= (normal.z >> 6) + (normal.z >> 7);
        GsSetProjection(100);
    } else {
        GsSetProjection(100);
    }
    EGSFrameSetPosition(contactFrame, 0, origin);
    EGSFrameSetOrientation(contactFrame, 0, &origin[1], 0);
    EGSDisplaySetAlternateViewpoint(contactFrame);
    losEndPointZ = endZ;
    D_80139C60[0] = origin->x + origin[1].x;
    contactScratch = sf_ws_matrix_80123600;
    D_80139C60[1] = origin->y + origin[1].y;
    D_80139C60[2] = origin->z + origin[1].z;
    far = endZ;
    if (targetDistanceLimit < far)
        far = targetDistanceLimit;
    if ((normal.y >= 0 ? normal.y : -normal.y) < 1001)
        D_801226B8 = far + 320;
    else
        D_801226B8 = far + 2000;
    losHitCount = 0;
    D_801226A4 = 0;
    *(GlRay *)losLine = *(GlRay *)origin;
    losBlocker = 0;
    if ((normal.y >= 0 ? normal.y : -normal.y) >= 2601 || (flag == 0 && losEndPointZ < 192))
        steep = 1;
    ex = D_80139C60[0];
    ez = D_80139C60[2];
    ox = origin->x;
    oz = origin->z;
    if (losEndPointZ != 0) {
        if (Q->sector >= 0) {
            link = ((GlLevData *)gLevData)->links[Q->sector] - 1;
            D_80139BAC.b4 = 1;
            D_80139BAC.b5 = 1;
            contactMode = 3;
            D_80139BAC.info = 0;
            D_80139BAC.b6 = 0;
            D_80139BAC.b7 = 0;
            D_80139BAC.wc = 0;
            D_80139BAC.b8 = 0;
            D_80139BAC.w10 = 0;
            for (i = -1;; link++, i++) {
                skip = 0;
                if (i < 0)
                    sector = Q->sector;
                else
                    sector = *link;
                if (sector > gTerrSectorCount)
                    break;
                model = ((GlTerrSector *)gTerrSector)[sector].model;
                if (model->active != 0) {
                    b = model->bounds;
                    if ((b->min_x < ox && ox < b->max_x && b->min_z < oz && oz < b->max_z)
                        || (b->min_x < ex && ex < b->max_x && b->min_z < ez && ez < b->max_z)
                        || (hit = &losHitArray[losHitCount], hit->owner = model,
                            LOSRotBoxV(model->bounds->box, losEndPointZ, hit, origin))) {
                        if (!skip && !(model->flags & 8)) {
                            D_80139A18[losWindowCount].a = 0;
                            EGSDisplayLOSSectorPolys(model->bounds->sector, steep, arg2, D_801226B8);
                        }
                    }
                }
            }
        }
        GobjLOSLoop(query, 1, 0);
        if (windows)
            GobjLOSLoop(query, 2, 0);
        /* FORCED scratch_call_asm: scratchpad stack switch + call (retail 0x8009BD88-0x8009BDB4) */
        SF_GL_FINISH(query, windows, 0);
    }
    SF_LOAD_DELAY_NOP(); /* FORCED: load-delay nop after the restore (retail 0x8009BDB4) */
}
/* SF3 unit: los_transform_face_to_world | LosTransformFaceToWorld */
#include "sf3/recovered.h"

/* LosTransformFaceToWorld: SYPHON.MAP name (SF2 counterpart at the same position after LOSSetupGTE, same 548-byte size). Transforms the three face vertices with ApplyMatrixLV plus the matrix translation, in place. */

typedef struct SfLosMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLosMatrix;
typedef struct SfLosVector { int32_t vx, vy, vz, pad; } SfLosVector;
typedef struct SfLosAnimFace {
    uint8_t pad_00[0x18];
    int16_t *vertex_18[3];
} SfLosAnimFace;

#define LOS_TRANSFORM_VERTEX(k) \
    v.vx = face->vertex_18[k][0]; \
    v.vy = face->vertex_18[k][1]; \
    v.vz = face->vertex_18[k][2]; \
    ApplyMatrixLV((const uint8_t *)matrix, (const uint32_t *)&v, (uint32_t *)&v); \
    v.vx += matrix->t[0]; \
    v.vy += matrix->t[1]; \
    v.vz += matrix->t[2]; \
    face->vertex_18[k][0] = v.vx; \
    face->vertex_18[k][1] = v.vy; \
    face->vertex_18[k][2] = v.vz

void LosTransformFaceToWorld(SfLosAnimFace *face, SfLosMatrix *matrix)
{
    SfLosVector v;

    LOS_TRANSFORM_VERTEX(0);
    LOS_TRANSFORM_VERTEX(1);
    LOS_TRANSFORM_VERTEX(2);
}

/* SF3 unit: gobj_los_loop | GobjLOSLoop */
#include "sf3/recovered.h"

/* GobjLOSLoop: SYPHON.MAP name (SF2 claude/sf2-match-main 7458bee twin, sf2_claude_main_r25.c, opcode shape identical,
 * unchanged; claude match-main round 10). Line-of-sight pass over the game objects linked into one sector (list heads
 * at 0x80139C2C): refreshes each object's hit box (InitBxv), skips the two excluded objects of the LOS request
 * (+0xA0/+0xA4), and either collects its sector polygons (EGSDisplayLOSSectorPolys, flag 0x1000000) into
 * losWindowList or tests its box (LOSRotBoxV) and appends a hit to losHitArray (max 20). One register hint: the
 * list node is in $18 (s2). */
static inline int32_t sfLosForced(uint8_t *obj, uint8_t *info) { return (obj[10] & 0x20) || (*(int32_t *)(info + 40) & 0x8000); } void GobjLOSLoop(uint8_t *los, int32_t sector)
{
    typedef struct { int32_t v[8]; } SfLosLine;
    typedef struct { int32_t x, y, z, pad; } SfLosVec;
    typedef struct { uint8_t pad_00[8]; void *sub_08; uint8_t sub_0c[8]; int32_t mode_14; } SfLosFace;
    typedef struct { uint8_t pad_00[8]; int32_t sector_08; uint8_t *box_0c; uint8_t pad_10[56]; uint8_t *obj_48; uint8_t *node_4c; } SfLosHit;
    typedef struct { uint8_t pad_00[8]; uint8_t *obj_08; int32_t sector_0c; } SfLosSectorHit;
    extern uint8_t *D_80139C2C[];
    extern SfLosLine losLine;
    extern SfLosFace losAnimFace;
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t losWindowCount;
    extern SfLosSectorHit losWindowList[];
    extern uint16_t D_801226A4;
    extern uint8_t D_80121EFC;
    extern int32_t D_801226B8;
    extern int16_t losEndPointZ;
    extern void LOSVectorNormal(void *in, void *out);
    extern void InitBxv(uint8_t *box);
    extern void LOSSetupGTE(uint32_t frame);
    extern int32_t LOSOnScreen(int32_t a, int32_t b);
    extern void EGSDisplayLOSSectorPolys(uint8_t *hmd, int32_t a, int32_t b, int32_t c);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result);
    SfLosLine line;
    SfLosLine dir;
    uint8_t *ex0 = *(uint8_t **)(los + 160);
    uint8_t *ex1 = *(uint8_t **)(los + 164);
    register uint8_t *node asm("$18") = D_80139C2C[sector];
    uint8_t *gobj;
    uint8_t *obj;
    uint8_t vis;
    SfLosHit *hit;
    uint8_t *info;
    uint8_t *box;
    int32_t flags;
    int32_t old;
    int32_t n;

    line = losLine;
    hit = &losHitArray[losHitCount];
    LOSVectorNormal(&losLine.v[4], &dir);
    losAnimFace.mode_14 = 3;
    losAnimFace.sub_08 = losAnimFace.sub_0c;
    for (; node != 0; node = *(uint8_t **)(node + 16)) {
        gobj = *(uint8_t **)node;
        obj = *(uint8_t **)(gobj + 8);
        info = *(uint8_t **)(obj + 16);
        vis = sfLosForced(obj, info);
        if (*(int32_t *)(info + 116) == -1)
            InitBxv(info);
        box = info + 48;
        if (!vis)
            *(int32_t *)(info + 48) = -1;
        else
            *(int32_t *)(info + 48) = 0;
        if (*(int32_t *)obj == 0 || gobj == ex1 || gobj == ex0)
            continue;
        LOSSetupGTE(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 12));
        if (!LOSOnScreen(6000, 150) && !vis)
            continue;
        hit->obj_48 = obj;
        flags = *(int32_t *)(info + 40);
        D_801226A4++;
        if (flags & 0x20000000)
            continue;
        if (D_80121EFC && (flags & 0x40000))
            continue;
        if (flags & 0x1000000) {
            old = losWindowCount;
            EGSDisplayLOSSectorPolys(*(uint8_t **)(*(uint8_t **)(obj + 16) + 32), 1, 1, D_801226B8);
            for (n = losWindowCount - old; n > 0; n--) {
                losWindowList[losWindowCount - n].obj_08 = obj;
                losWindowList[losWindowCount - n].sector_0c = sector;
            }
        } else if (LOSRotBoxV(box, losEndPointZ, hit, &losLine)) {
            hit->node_4c = node;
            hit->sector_08 = sector;
            hit->box_0c = box;
            if (losHitCount < 19)
                losHitCount++;
            hit = &losHitArray[losHitCount];
        }
    }
}

/* SF3 unit: los_intersect_xy_point_face | iLOSGeometry_GetIntersectXYPoint2Face */
#include "sf3/recovered.h"

/* iLOSGeometry_GetIntersectXYPoint2Face: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x8009A670); symbols relocated to SF3 addresses. */

uint8_t iLOSGeometry_GetIntersectXYPoint2Face(int32_t *point, uint8_t *face, int32_t tolerance, int32_t *out)
{
    typedef struct SfLosV4 { int32_t x, y, z, w; } SfLosV4;
    extern void LOSVectorNormal(SfLosV4 *in, SfLosV4 *out);
    extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongZ(int32_t *point, uint8_t *face, int32_t *out);
    int32_t side = *(int32_t *)(face + 0x4c);
    int32_t count = *(int32_t *)face;
    SfLosV4 *verts = (SfLosV4 *)(face + 4);
    SfLosV4 n;
    SfLosV4 d;
    int32_t i, j, dot;
    SfLosV4 *a, *b;

    if (side == 0)
        goto fail;
    {
        i = 0;
        if (i < count) {
            a = verts;
            do {
                j = i + 1;
                if (j == count)
                    j = 0;
                b = (SfLosV4 *)(j * 16 + (uintptr_t)verts);
                n.x = a->y - b->y;
                n.y = b->x - a->x;
                n.z = 0;
                LOSVectorNormal(&n, &n);
                d.x = point[0] - a->x;
                d.y = point[1] - a->y;
                dot = d.x * n.x + d.y * n.y;
                if (side < 0 && dot > tolerance)
                    return 0;
                if (side > 0 && dot < -tolerance) {
fail:
                    return 0;
                }
                i++;
                a++;
            } while (i < count);
        }
        out[0] = point[0];
        out[1] = point[1];
        return EGSGeometryINT_PointProjectOnFacePlaneAlongZ(point, face, out + 2);
    }
}

/* SF3 unit: los_geometry_intersect_line2animfaceplane | LOSGeometry_GetIntersectLine2AnimFacePlane */
#include "sf3/recovered.h"

/* LOSGeometry_GetIntersectLine2AnimFacePlane: name from the SF2 prototype SYPHON.MAP (same position and size, 636 bytes). Transforms an animated face into LOS-line space (losMatrix.308/inverseLosMatrix.309 are function statics in the SF2 MAP; here externs losMatrix308/inverseLosMatrix309), intersects it with iLOSGeometry_GetIntersectXYPoint2Face and maps the hit back to world space. SDK callees named from the SF2 MAP LIBGTE order (RotTrans, SetTransMatrix, ApplyRotMatrix, SetRotMatrix). losZeroVector (rodata 0x8010D7F0) is a guessed name. Struct layouts are guesses. */

typedef struct SfLgSVec { int16_t x, y, z, pad; } SfLgSVec;
typedef struct SfLgVec { int32_t x, y, z, pad; } SfLgVec;
typedef struct SfLgAnimFace {
    uint8_t pad_00[8];
    SfLgSVec *normal;
    uint8_t pad_0c[8];
    int32_t count;
    SfLgSVec *verts[4];
} SfLgAnimFace;
typedef struct SfLgLine {
    SfLgVec pos;
    SfLgVec dir;
} SfLgLine;
typedef struct SfLgPoly {
    int32_t count;
    SfLgVec pts[4];
    SfLgVec normal;
} SfLgPoly;

extern const SfLgVec losZeroVector;
extern SfMatrixView32 losMatrix308;
extern SfMatrixView32 inverseLosMatrix309;
extern void AnimFaceCalculateUnitNormal(SfLgAnimFace *face);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void EGSGeometry_UnitVectorToRotationMatrix(SfLgVec *dir, int32_t roll, SfMatrixView32 *m);
extern void SetRotMatrix(SfMatrixView32 *m);
extern void SetTransMatrix(SfMatrixView32 *m);
extern void RotTrans(SfLgSVec *v, SfLgVec *out, int32_t *flag);
extern void ApplyRotMatrix(SfLgSVec *v, SfLgVec *out);
extern uint8_t iLOSGeometry_GetIntersectXYPoint2Face(const SfLgVec *point, SfLgPoly *poly, int32_t flags, SfLgVec *out);

int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(SfLgLine *line, SfLgAnimFace *face, SfLgVec *out, SfLgVec *normal)
{
    SfLgPoly poly;
    SfLgVec origin;
    SfLgVec dir;
    int32_t flag;
    int32_t count = face->count;
    int32_t i;
    SfLgSVec *n;
    uint8_t hit;

    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    n = face->normal;
    AnimFaceCalculateUnitNormal(face);
    normal->x = n->x;
    normal->y = n->y;
    normal->z = n->z;
    origin = losZeroVector;
    poly.count = count;
    PushMatrix();
    GTEMath_VectorNormal((const uint32_t *)&line->dir, (uint32_t *)&dir);
    EGSGeometry_UnitVectorToRotationMatrix(&dir, 0, &losMatrix308);
    losMatrix308.translation[0] = line->pos.x;
    losMatrix308.translation[1] = line->pos.y;
    losMatrix308.translation[2] = line->pos.z;
    EGSMath_MatrixInvert(&losMatrix308, &inverseLosMatrix309);
    SetRotMatrix(&inverseLosMatrix309);
    SetTransMatrix(&inverseLosMatrix309);
    for (i = 0; i < count; i++) {
        RotTrans(face->verts[i], &poly.pts[i], &flag);
    }
    ApplyRotMatrix(face->normal, &poly.normal);
    hit = iLOSGeometry_GetIntersectXYPoint2Face(&origin, &poly, 0x2140, out);
    if (hit) {
        ApplyMatrixLV((const uint8_t *)&losMatrix308, (const uint32_t *)out, (uint32_t *)out);
        out->x += losMatrix308.translation[0];
        out->y += losMatrix308.translation[1];
        out->z += losMatrix308.translation[2];
    }
    PopMatrix();
    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    face->normal->y = -face->normal->y;
    return hit == 0;
}

/* SF3 unit: los_sort_hits | LOSSortHits */
/* LOSSortHits: ported from SF2 src/recovered/sf2_sweep_round9.c (SF2 0x8009AA5C, 568 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 0x8009D244 twin; body unchanged. */
#include "sf2/recovered.h"

/* LOSSortHits: Recomputes each LOS hit depth, drops hits nearer than the D_8011F1C4 minimum, adjusts object hits from their gobj and bubble-sorts the kept hits by depth. */
void LOSSortHits(void)
{
    typedef struct SfLosHit {
        uint32_t pad_00;
        uint32_t z;
        int32_t type;
        uint8_t pad_0c[20];
        int32_t point[3];
        uint8_t pad_2c[28];
        uint8_t *owner;
        uint8_t pad_4c[4];
    } SfLosHit;
    extern uint32_t sfLosSortedCount __asm__("losSortedCount");
    extern SfLosHit *losHitsSorted[];
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t D_8011F1C4 __asm__("D_80121EF8");
    extern uint8_t gEGSIdentityMatrix[];
    extern void LOSSetupGTE(void *matrix);
    extern uint32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z);
    SfLosHit *hit;
    SfLosHit *a;
    SfLosHit *b;
    uint8_t *runtime;
    int32_t *t;
    uint32_t i;
    uint32_t swapped;
    uint8_t is_object;

    sfLosSortedCount = 0;
    LOSSetupGTE(gEGSIdentityMatrix);
    for (i = 0; i < losHitCount; i++) {
        hit = &losHitArray[i];
        is_object = (uint32_t)(hit->type - 1) < 2;
        hit->z = LOSCalculateZ(hit->point[0], hit->point[1], hit->point[2]);
        if (D_8011F1C4 != 0 && (hit->type != 0 ? hit->z + 27 : hit->z) < D_8011F1C4)
            continue;
        if (is_object) {
            runtime = gGobjArray[*(uint16_t *)(hit->owner + 20) & 0x3FF];
            if (runtime != 0) {
                if ((uint32_t)(runtime[38] - 1) < 2) {
                    t = (int32_t *)(*(uint8_t **)(*(uint8_t **)(runtime + 8) + 12) + 20);
                    hit->z = LOSCalculateZ(t[0], -t[1], t[2]);
                } else if (hit->z > 32) {
                    hit->z -= 32;
                }
            }
        }
        if (hit->z != 0)
            losHitsSorted[sfLosSortedCount++] = &losHitArray[i];
    }
    if (sfLosSortedCount < 2)
        return;
    swapped = sfLosSortedCount;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < sfLosSortedCount - 1; i++) {
            a = losHitsSorted[i];
            b = losHitsSorted[i + 1];
            if (a->z > b->z) {
                swapped++;
                losHitsSorted[i] = b;
                losHitsSorted[i + 1] = a;
            }
        }
    }
}

/* SF3 unit: los_verify_hits | iLOSVerifyHits */
#include "sf3/recovered.h"

/* iLOSVerifyHits: name is a GUESS - SF3 split the back half of SYPHON.MAP LOSVerifyHits (SF2 0x8009AC94, 492 bytes) into this helper, called from LOSVerifyHits; the SF3 body adds a material penetration test. Walks the sorted LOS hits, marks blocking/penetrable hits and collects up to 7 type-2 hits within losMaxDistance+20. Global names losTestHit/losBlocker/losSortedCount/losHitsSorted follow the SF2 MAP by layout; losSourceGobj (the LOS source gobj, los->0xA0), losSourceWeapon (weapon index of the source), losMaterialLimit, losMaterialStrength, losResultCount, losResultHits, losResultGobjs are GUESSES. Material compare through int locals keeps the signed slt. */

typedef struct SfLosVHit {
    uint32_t flags;
    uint32_t distance;
    int32_t type;
    uint8_t pad_0c[0x3C];
    uint8_t *gobj;
    uint16_t *face;
} SfLosVHit;

extern uint32_t losSortedCount;
extern SfLosVHit *losTestHit;
extern SfLosVHit *losBlocker;
extern SfLosVHit *losHitsSorted[];
extern int32_t losSourceWeapon;
extern uint8_t losMaterialLimit[] __asm__("D_80116D50");
extern uint8_t losMaterialStrength[] __asm__("D_80116D78");
extern int16_t losMaxDistance __asm__("losEndPointZ");
extern uint8_t *losSourceGobj;
extern uint32_t losResultCount;
extern SfLosVHit *losResultHits[];
extern SfAddress losResultGobjs[];


void iLOSVerifyHits(void)
{

    uint32_t i;

    losTestHit = 0;
    for (i = 0; i < losSortedCount; i++) {
        SfLosVHit *hit = losHitsSorted[i];
        int32_t type = hit->type;

        hit->flags = 0;
        if (type == 0) {
            uint16_t *face = hit->face;
            int32_t mat = face[1] & 0x1F;
            int32_t limit, strength;
            hit->flags = 0x402;
            if (losSourceGobj && (limit = losMaterialLimit[losSourceWeapon], strength = losMaterialStrength[mat], limit >= strength)) {
                hit->type = -1;
                hit->flags = 1;
                if (face[1] & 0x20) {
                    hit->flags = 17;
                }
                if (losTestHit == 0) {
                    hit->flags |= 0x100;
                    losTestHit = hit;
                }
                continue;
            }
        }
        if (type == 666) {
            continue;
        }
        if (hit->distance > (uint32_t)losMaxDistance || type != 2) {
            uint32_t flags = hit->flags;
            losBlocker = hit;
            hit->flags = flags | 0x400;
            if (losTestHit == 0) {
                hit->flags = flags | 0x500;
                losTestHit = hit;
            }
            if (type == 1) {
                hit->flags |= 8;
            }
            return;
        }
        if (hit->distance < (uint32_t)(losMaxDistance + 20) && hit->type == 2) {
            int32_t id = hit ? (*(uint16_t *)(hit->gobj + 20) & 0x3FF) : -1;
            if (losResultCount >= 7) {
                return;
            }
            losResultHits[losResultCount] = hit;
            losResultGobjs[losResultCount] = gGobjArray[id];
            losResultCount++;
            hit->flags |= 4;
        }
    }
}

/* SF3 unit: los_process_hits | LOSVerifyHits */
#include "sf3/recovered.h"

/* LOSVerifyHits: SYPHON.MAP name by position and role (SF2 LOSVerifyHits 0x8009AC94 = this front half + iLOSVerifyHits; called from GTELOSFinish, followed by AnimFaceCalculateUnitNormal). Callee 0x8009D244 LOSSortHits by SF2 map order, 0x8009D47C iLOSVerifyHits is a guessed name; globals losResultCount 0x8012268C and losMaxDistance 0x801226BC are guessed names. Copies the nearest sorted hit into the LOS request. The block-scope alias of losHitsSorted keeps gcc from reusing the pointer loaded for the test, as retail reloads it. */

typedef struct SfLosVec { int32_t x, y, z, w; } SfLosVec;
typedef struct SfLosFace { int32_t w[5]; } SfLosFace;
typedef struct SfLosHit {
    uint8_t *gobj_00;
    uint32_t distance_04;
    uint8_t pad_08[8];
    SfLosVec normal_10;
    SfLosVec point_20;
    uint8_t pad_30[0x1C];
    SfLosFace *face_4c;
} SfLosHit;
typedef struct SfLosRequest {
    uint8_t pad_00[0xE8];
    uint32_t distance_e8;
    uint8_t hit_ec;
    uint8_t pad_ed[3];
    SfLosVec point_f0;
    SfLosVec normal_100;
    SfLosFace face_110;
} SfLosRequest;

void LOSVerifyHits(SfLosRequest *los)
{
    extern int32_t losResultCount;
    extern int32_t losSortedCount;
    extern int16_t losMaxDistance __asm__("losEndPointZ");
    extern SfLosHit *losHitsSorted;
    extern void LOSSortHits(SfLosRequest *los);
    extern void iLOSVerifyHits(void);

    losResultCount = 0;
    LOSSortHits(los);
    if (losSortedCount && losHitsSorted->distance_04 < losMaxDistance) {
        extern SfLosHit *sorted_hits __asm__("losHitsSorted");
        SfLosHit *hit = sorted_hits;
        los->hit_ec = 1;
        los->distance_e8 = hit->distance_04;
        los->face_110 = *hit->face_4c;
        los->point_f0 = hit->point_20;
        los->normal_100 = hit->normal_10;
    }
    iLOSVerifyHits();
}

