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
